#include "pdx.h"

/* Keil long-value helpers 0x0dc7 and 0x0e08 use most-significant byte first
 * in XDATA. This differs from the update file's little-endian length prefix.
 */
static uint32_t load_xdata_be32(uint16_t address)
{
    return ((uint32_t)PDX_XDATA(address) << 24) |
           ((uint32_t)PDX_XDATA(address + 1u) << 16) |
           ((uint32_t)PDX_XDATA(address + 2u) << 8) |
           (uint32_t)PDX_XDATA(address + 3u);
}

static void store_xdata_be32(uint16_t address, uint32_t value)
{
    PDX_XDATA(address) = (uint8_t)(value >> 24);
    PDX_XDATA(address + 1u) = (uint8_t)(value >> 16);
    PDX_XDATA(address + 2u) = (uint8_t)(value >> 8);
    PDX_XDATA(address + 3u) = (uint8_t)value;
}

/* Bank-1 selector fragment: CPU 0xdbc8..0xdbe7, body 0x15b33..0x15b52.
 * The source routine fetches the selector twice through 0xa9e6. This helper
 * models one stable selector value, not concurrent changes to that buffer.
 * It excludes all later range checks and packet completion side effects.
 */
bool pdx_selector_bits_window_dbc8(uint8_t selector)
{
    uint8_t command = selector & 0x7fu;
    if (command != 0x50 && command != 0x51)
        return false;

    PDX_XDATA(0x0004) = selector & 1u;
    PDX_XDATA(0x0005) = (selector >> 7) & 1u;
    return true;
}

/* Combined address expression from body 0x343f..0x345c and
 * 0xdb70..0xdb8e. Inputs correspond to XDATA 0x0004, 0x0005 and
 * the per-segment long value. Arithmetic wraps at 32 bits as on the 8051.
 * This describes a running updater, not independently inspected boot ROM.
 */
uint32_t pdx_payload_address(uint8_t image_flag, uint8_t segment_flag,
                             uint32_t segment_offset)
{
    uint32_t base = segment_flag != 0 ? 0x10000u : 0x100u;
    if (image_flag != 0)
        base += 0x20000u;
    return base + segment_offset;
}

/* Address-only expression from body 0xd3a4..0xd3de. Table indices other than
 * 0 or 1 are rejected. The caller retains the original erase/program gates.
 */
bool pdx_config_address(uint8_t image_flag, uint8_t table_index,
                        uint32_t *address)
{
    if (table_index > 1)
        return false;
    *address = (image_flag != 0 ? 0x20000u : 0) +
               (table_index == 1 ? 0x80u : 0);
    return true;
}

/* Complete bank-0 wrapper, body [0xdb6a, 0xdba2).
 * The page driver's length input is the big-endian word at XDATA 0x0ad8;
 * its status is returned in R7.
 */
uint8_t pdx_program_image_db6a(uint32_t relative_address)
{
    store_xdata_be32(0x0acd, relative_address);
    if (PDX_XDATA(0x0004) != 0)
        relative_address += 0x20000u;

    PDX_XDATA(0x0ad8) = PDX_XDATA(0x0ad1);
    PDX_XDATA(0x0ad9) = PDX_XDATA(0x0ad2);
    PDX_XDATA(0x0ada) = PDX_XDATA(0x0b72); /* 0xb7dc helper side effect. */
    return pdx_page_program_b168(relative_address);
}

/* Complete bank-0 wrapper, body [0xe6b6, 0xe6c9). */
uint8_t pdx_program_length_forwarder_e6b6(uint32_t relative_address)
{
    PDX_XDATA(0x0ad1) = PDX_XDATA(0x0ab1);
    PDX_XDATA(0x0ad2) = PDX_XDATA(0x0ab2);
    return pdx_program_image_db6a(relative_address);
}

/* Complete bank-0 wrapper, body [0xd3a1, 0xd3ec).
 * The implementation retains the unknown preparation gate and the special
 * table-0 call at 0xc5d0. No claim is made about flash erase or unlock policy.
 */
uint8_t pdx_config_program_d3a1(void)
{
    pdx_unknown_bank0_e301();
    uint8_t table_index = PDX_XDATA(0x0213);
    if (table_index > 1)
        return 0;
    uint8_t table_offset = table_index == 1 ? 0x80 : 0;

    if (PDX_XDATA(0x0213) == 0 &&
        pdx_unknown_bank0_c5d0_result_r7() == 0)
        return 0;

    uint32_t address = table_offset;
    if (PDX_XDATA(0x0004) != 0)
        address += 0x20000u;

    PDX_XDATA(0x0ad8) = 0;
    PDX_XDATA(0x0ad9) = 0x80;
    PDX_XDATA(0x0ada) = PDX_XDATA(0x0b72);
    return pdx_page_program_b168(address);
}

/* Contiguous page-driver fragment, body [0xb186, 0xb1a8), including helpers
 * 0xb7d4, 0xb7f1, and 0xb7ff. This sets SPI Page Program opcode 0x02 and
 * the three address bytes. Buffer setup, triggering, chunking, and polling
 * are recovered in pdx_page_program_b168 below.
 */
void pdx_spi_program_setup_window_b186(void)
{
    pdx_mmio_write(0xc8aa, 0x02);
    pdx_mmio_write(0xc8ac, (pdx_mmio_read(0xc8ac) & 0xfcu) | 0x03u);

    uint32_t address = load_xdata_be32(0x0ad4);
    pdx_mmio_write(0xc8a1, (uint8_t)address);
    address = load_xdata_be32(0x0ad4); /* Helpers reload the scratch long. */
    pdx_mmio_write(0xc8a2, (uint8_t)(address >> 8));
    address = load_xdata_be32(0x0ad4);
    pdx_mmio_write(0xc8ab, (uint8_t)(address >> 16));
}

static uint16_t load_xdata_be16(uint16_t address)
{
    return (uint16_t)(((uint16_t)PDX_XDATA(address) << 8) |
                      PDX_XDATA(address + 1u));
}

static void store_xdata_be16(uint16_t address, uint16_t value)
{
    PDX_XDATA(address) = (uint8_t)(value >> 8);
    PDX_XDATA(address + 1u) = (uint8_t)value;
}

/* Helper 0xb814 copies a big-endian count to controller C8A3/C8A4. */
static void spi_count(uint16_t count)
{
    pdx_mmio_write(0xc8a3, (uint8_t)(count >> 8));
    pdx_mmio_write(0xc8a4, (uint8_t)count);
}

/* Repeated in 0xbd73 and 0xb208. The original has no timeout on this
 * controller-completion loop. It is distinct from flash-ready polling.
 */
static void spi_trigger_and_wait(void)
{
    pdx_mmio_write(0xc8a9, 1);
    while ((pdx_mmio_read(0xc8a9) & 1u) != 0) {
        /* Hardware clears the trigger bit. */
    }
}

/* Complete helper, body [0xb7ac, 0xb7bf). Scratch 0x0add is the
 * 32-bit command address; 0x0ae1 is the 16-bit transfer count.
 */
void pdx_spi_clear_command_scratch_b7ac(void)
{
    store_xdata_be32(0x0add, 0);
    store_xdata_be16(0x0ae1, 0);
}

/* Complete routine, body [0xbd0b, 0xbd94). The operation names of C8AD
 * bits 4..7 are unverified; their exact opcode-dependent effects are retained.
 * Callers supply opcode in R7 and additional C8AC bits in R5. No validation
 * or masking of those mode bits is added here.
 */
void pdx_spi_command_bd0b(uint8_t opcode, uint8_t mode_bits)
{
    if (opcode == 0x0b || opcode == 0x3b || opcode == 0xbb) {
        pdx_mmio_write(0xc8ad, (pdx_mmio_read(0xc8ad) & 0xefu) | 0x10u);
        if (opcode == 0x3b || opcode == 0xbb)
            pdx_mmio_write(0xc8ad, (pdx_mmio_read(0xc8ad) & 0xdfu) | 0x20u);
        if (opcode == 0xbb) {
            pdx_mmio_write(0xc8ad, (pdx_mmio_read(0xc8ad) & 0xbfu) | 0x40u);
            pdx_mmio_write(0xc8ad, (pdx_mmio_read(0xc8ad) & 0x7fu) | 0x80u);
            pdx_mmio_write(0xc89f, 0);
        }
    }

    pdx_mmio_write(0xc8ad, pdx_mmio_read(0xc8ad) & 0xfeu);
    pdx_mmio_write(0xc8ae, 0);
    pdx_mmio_write(0xc8af, 0);
    pdx_mmio_write(0xc8aa, opcode);
    pdx_mmio_write(0xc8ac, (pdx_mmio_read(0xc8ac) & 0xfcu) | mode_bits);

    uint32_t address = load_xdata_be32(0x0add);
    pdx_mmio_write(0xc8a1, (uint8_t)address);
    address = load_xdata_be32(0x0add);
    pdx_mmio_write(0xc8a2, (uint8_t)(address >> 8));
    address = load_xdata_be32(0x0add);
    pdx_mmio_write(0xc8ab, (uint8_t)(address >> 16));
    spi_count(load_xdata_be16(0x0ae1));
    spi_trigger_and_wait();

    pdx_mmio_write(0xc8ad, pdx_mmio_read(0xc8ad) & 0xefu);
    pdx_mmio_write(0xc8ad, pdx_mmio_read(0xc8ad) & 0xdfu);
    pdx_mmio_write(0xc8ad, pdx_mmio_read(0xc8ad) & 0xbfu);
    pdx_mmio_write(0xc8ad, pdx_mmio_read(0xc8ad) & 0x7fu);
}

/* Complete helper, body [0xe824, 0xe82e). Exact command-write order. */
void pdx_timer_stop_e824(void)
{
    pdx_mmio_write(0xcc11, 4);
    pdx_mmio_write(0xcc11, 2);
}

/* Complete routine, body [0xe457, 0xe473). The argument units and physical
 * timer frequency are not recovered. R7 selects CC10's low bits; R4:R5
 * supplies the reload word.
 */
void pdx_timer_start_e457(uint8_t timer_selector, uint16_t reload)
{
    pdx_timer_stop_e824();
    pdx_mmio_write(0xcc10, (pdx_mmio_read(0xcc10) & 0xf8u) | timer_selector);
    pdx_mmio_write(0xcc12, (uint8_t)(reload >> 8));
    pdx_mmio_write(0xcc13, (uint8_t)reload);
    pdx_mmio_write(0xcc11, 1);
}

/* Complete routine, body [0xde8e, 0xdec0). Polls SPI Read Status (0x05),
 * testing the received byte at XDATA 0x7000 bit 0. Timer status CC11.1 ends
 * the operation with R7=0. Ready status stops the timer and returns R7=1.
 * timeout_argument*0x5a-1 is a timer reload expression, not a duration claim.
 */
uint8_t pdx_flash_wait_ready_de8e(uint8_t timeout_argument)
{
    uint16_t reload = (uint16_t)((uint16_t)timeout_argument * 0x5au - 1u);
    pdx_timer_start_e457(5, reload);

    for (;;) {
        /* 0xb7bf + 0xb80d zero the address and set transfer count to one. */
        store_xdata_be32(0x0add, 0);
        store_xdata_be16(0x0ae1, 1);
        pdx_spi_command_bd0b(0x05, 0);

        if ((pdx_mmio_read(0x7000) & 1u) == 0) {
            pdx_timer_stop_e824();
            return 1;
        }
        if ((pdx_mmio_read(0xcc11) & 2u) != 0)
            return 0;
    }
}

/* Complete page driver, body [0xb168, 0xb22f).
 *
 * Inputs: raw_flash_address in R4:R5:R6:R7, remaining length in the
 * big-endian word at XDATA 0x0ad8, chunk limit in byte 0x0ada.
 * The transfer buffer itself is selected by controller configuration outside
 * this routine; buffer_offset models compiler scratch IDATA 0x51:0x52.
 *
 * Each iteration sends Write Enable (0x06), configures Page Program (0x02),
 * executes one chunk, then polls flash status. Non-final chunks advance the
 * address, reduce remaining length, and advance the controller buffer offset.
 * A final chunk clears remaining length without advancing the address.
 *
 * The original sends even a zero-length final transaction. A zero chunk limit
 * with nonzero remaining length makes no progress unless a status failure
 * ends the operation. The controller busy loops have no timeout. These edge
 * cases are preserved rather than replaced with new guards.
 */
uint8_t pdx_page_program_b168(uint32_t raw_flash_address)
{
    store_xdata_be32(0x0ad4, raw_flash_address);
    uint16_t buffer_offset = 0;

    for (;;) {
        pdx_spi_clear_command_scratch_b7ac();
        pdx_spi_command_bd0b(0x06, 0);

        /* Helper 0xb83a sets C8AD.0 and returns DPTR=C8AE. */
        pdx_mmio_write(0xc8ad, (pdx_mmio_read(0xc8ad) & 0xfeu) | 1u);
        pdx_mmio_write(0xc8ae, (uint8_t)(buffer_offset >> 8));
        pdx_mmio_write(0xc8af, (uint8_t)buffer_offset);
        pdx_spi_program_setup_window_b186();

        uint16_t remaining = load_xdata_be16(0x0ad8);
        uint8_t chunk_limit = PDX_XDATA(0x0ada);
        if (remaining > chunk_limit) {
            spi_count(chunk_limit);
            uint32_t next_address = load_xdata_be32(0x0ad4) + chunk_limit;
            store_xdata_be32(0x0ad4, next_address);
            store_xdata_be16(0x0ad8, (uint16_t)(remaining - chunk_limit));
            buffer_offset = (uint16_t)(buffer_offset + chunk_limit);
        } else {
            spi_count(remaining);
            store_xdata_be16(0x0ad8, 0);
        }

        spi_trigger_and_wait();
        if (pdx_flash_wait_ready_de8e(1) == 0)
            return 0;
        if (load_xdata_be16(0x0ad8) == 0)
            return 1;
    }
}
