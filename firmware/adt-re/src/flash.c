/* Reviewed flash algorithms. Reproduce with tools/build_curated_sources.py.
 * Full byte evidence remains in ../annotated/evidence.json. */
#include "flash.h"

/* Keil long-value helpers 0x0dc7 and 0x0e08 use most-significant byte first
 * in XDATA. This differs from the update file's little-endian length prefix.
 */
static uint32_t ram_read_u32(uint16_t address)
{
    return ((uint32_t)RAM8(address) << 24) |
           ((uint32_t)RAM8(address + 1u) << 16) |
           ((uint32_t)RAM8(address + 2u) << 8) |
           (uint32_t)RAM8(address + 3u);
}

static void ram_write_u32(uint16_t address, uint32_t value)
{
    RAM8(address) = (uint8_t)(value >> 24);
    RAM8(address + 1u) = (uint8_t)(value >> 16);
    RAM8(address + 2u) = (uint8_t)(value >> 8);
    RAM8(address + 3u) = (uint8_t)value;
}

/* Bank-1 selector fragment: CPU 0xdbc8..0xdbe7, body 0x15b33..0x15b52.
 * The source routine fetches the selector twice through 0xa9e6. This helper
 * models one stable selector value, not concurrent changes to that buffer.
 * It excludes all later range checks and packet completion side effects.
 */
bool update_decode_selector(uint8_t selector)
{
    uint8_t command = selector & 0x7fu;
    if (command != 0x50 && command != 0x51)
        return false;

    RAM8(RAM_FLASH_IMAGE_REGION) = selector & 1u;
    RAM8(RAM_FLASH_PAYLOAD_SEGMENT) = (selector >> 7) & 1u;
    return true;
}

/* Combined address expression from body 0x343f..0x345c and
 * 0xdb70..0xdb8e. Inputs correspond to XDATA 0x0004, 0x0005 and
 * the per-segment long value. Arithmetic wraps at 32 bits as on the 8051.
 * This describes a running updater, not independently inspected boot ROM.
 */
uint32_t update_payload_address(uint8_t image_flag, uint8_t segment_flag,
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
bool configuration_flash_address(uint8_t image_flag, uint8_t table_index,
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
uint8_t update_program_image(uint32_t relative_address)
{
    ram_write_u32(RAM_FLASH_ARGUMENT_ADDRESS, relative_address);
    if (RAM8(RAM_FLASH_IMAGE_REGION) != 0)
        relative_address += 0x20000u;

    RAM8(RAM_PROGRAM_REMAINING) = RAM8(RAM_COMMAND_ARGUMENT0);
    RAM8(0x0ad9) = RAM8(RAM_COMMAND_ARGUMENT1);
    RAM8(RAM_PROGRAM_CHUNK_LIMIT) = RAM8(RAM_SPI_DEFAULT_CHUNK_LIMIT); /* 0xb7dc helper side effect. */
    return flash_program_pages(relative_address);
}

/* Complete bank-0 wrapper, body [0xe6b6, 0xe6c9). */
uint8_t update_program_transfer(uint32_t relative_address)
{
    RAM8(RAM_COMMAND_ARGUMENT0) = RAM8(RAM_FLASH_TRANSFER_LENGTH_HIGH);
    RAM8(RAM_COMMAND_ARGUMENT1) = RAM8(RAM_FLASH_TRANSFER_LENGTH_LOW);
    return update_program_image(relative_address);
}

/* Complete bank-0 wrapper, body [0xd3a1, 0xd3ec).
 * The implementation retains the unknown preparation gate and the special
 * table-0 call at 0xc5d0. No claim is made about flash erase or unlock policy.
 */
uint8_t configuration_program_table(void)
{
    firmware_service_run(SERVICE_PREPARE_CONFIGURATION_PROGRAM);
    uint8_t table_index = RAM8(RAM_CONFIGURATION_TABLE_INDEX);
    if (table_index > 1)
        return 0;
    uint8_t table_offset = table_index == 1 ? 0x80 : 0;

    if (RAM8(RAM_CONFIGURATION_TABLE_INDEX) == 0 &&
        firmware_service_result(SERVICE_CONFIGURATION_PROGRAM_GATE) == 0)
        return 0;

    uint32_t address = table_offset;
    if (RAM8(RAM_FLASH_IMAGE_REGION) != 0)
        address += 0x20000u;

    RAM8(RAM_PROGRAM_REMAINING) = 0;
    RAM8(0x0ad9) = 0x80;
    RAM8(RAM_PROGRAM_CHUNK_LIMIT) = RAM8(RAM_SPI_DEFAULT_CHUNK_LIMIT);
    return flash_program_pages(address);
}

/* Contiguous page-driver fragment, body [0xb186, 0xb1a8), including helpers
 * 0xb7d4, 0xb7f1, and 0xb7ff. This sets SPI Page Program opcode 0x02 and
 * the three address bytes. Buffer setup, triggering, chunking, and polling
 * are recovered in flash_program_pages below.
 */
void spi_prepare_page_program(void)
{
    register_write(REG_SPI_OPCODE, 0x02);
    register_write(REG_SPI_ADDRESS_MODE, (register_read(REG_SPI_ADDRESS_MODE) & 0xfcu) | 0x03u);

    uint32_t address = ram_read_u32(RAM_PROGRAM_ADDRESS);
    register_write(REG_SPI_ADDRESS_LOW, (uint8_t)address);
    address = ram_read_u32(RAM_PROGRAM_ADDRESS); /* Helpers reload the scratch long. */
    register_write(REG_SPI_ADDRESS_MID, (uint8_t)(address >> 8));
    address = ram_read_u32(RAM_PROGRAM_ADDRESS);
    register_write(REG_SPI_ADDRESS_HIGH, (uint8_t)(address >> 16));
}

static uint16_t ram_read_u16(uint16_t address)
{
    return (uint16_t)(((uint16_t)RAM8(address) << 8) |
                      RAM8(address + 1u));
}

static void ram_write_u16(uint16_t address, uint16_t value)
{
    RAM8(address) = (uint8_t)(value >> 8);
    RAM8(address + 1u) = (uint8_t)value;
}

/* Helper 0xb814 copies a big-endian count to controller C8A3/C8A4. */
static void spi_count(uint16_t count)
{
    register_write(REG_SPI_COUNT_HIGH, (uint8_t)(count >> 8));
    register_write(REG_SPI_COUNT_LOW, (uint8_t)count);
}

/* Repeated in 0xbd73 and 0xb208. The original has no timeout on this
 * controller-completion loop. It is distinct from flash-ready polling.
 */
static void spi_trigger_and_wait(void)
{
    register_write(REG_SPI_START_STATUS, 1);
    while ((register_read(REG_SPI_START_STATUS) & 1u) != 0) {
        /* Hardware clears the trigger bit. */
    }
}

/* Complete helper, body [0xb7ac, 0xb7bf). Scratch 0x0add is the
 * 32-bit command address; 0x0ae1 is the 16-bit transfer count.
 */
void spi_clear_command_parameters(void)
{
    ram_write_u32(RAM_SPI_COMMAND_ADDRESS, 0);
    ram_write_u16(RAM_SPI_COMMAND_COUNT, 0);
}

/* Complete routine, body [0xbd0b, 0xbd94). The operation names of C8AD
 * bits 4..7 are unverified; their exact opcode-dependent effects are retained.
 * Callers supply opcode in R7 and additional C8AC bits in R5. No validation
 * or masking of those mode bits is added here.
 */
void spi_execute_command(uint8_t opcode, uint8_t mode_bits)
{
    if (opcode == 0x0b || opcode == 0x3b || opcode == 0xbb) {
        register_write(REG_SPI_TRANSFER_FLAGS, (register_read(REG_SPI_TRANSFER_FLAGS) & 0xefu) | 0x10u);
        if (opcode == 0x3b || opcode == 0xbb)
            register_write(REG_SPI_TRANSFER_FLAGS, (register_read(REG_SPI_TRANSFER_FLAGS) & 0xdfu) | 0x20u);
        if (opcode == 0xbb) {
            register_write(REG_SPI_TRANSFER_FLAGS, (register_read(REG_SPI_TRANSFER_FLAGS) & 0xbfu) | 0x40u);
            register_write(REG_SPI_TRANSFER_FLAGS, (register_read(REG_SPI_TRANSFER_FLAGS) & 0x7fu) | 0x80u);
            register_write(REG_SPI_RECEIVE_MODE, 0);
        }
    }

    register_write(REG_SPI_TRANSFER_FLAGS, register_read(REG_SPI_TRANSFER_FLAGS) & 0xfeu);
    register_write(REG_SPI_BUFFER_OFFSET_HIGH, 0);
    register_write(REG_SPI_BUFFER_OFFSET_LOW, 0);
    register_write(REG_SPI_OPCODE, opcode);
    register_write(REG_SPI_ADDRESS_MODE, (register_read(REG_SPI_ADDRESS_MODE) & 0xfcu) | mode_bits);

    uint32_t address = ram_read_u32(RAM_SPI_COMMAND_ADDRESS);
    register_write(REG_SPI_ADDRESS_LOW, (uint8_t)address);
    address = ram_read_u32(RAM_SPI_COMMAND_ADDRESS);
    register_write(REG_SPI_ADDRESS_MID, (uint8_t)(address >> 8));
    address = ram_read_u32(RAM_SPI_COMMAND_ADDRESS);
    register_write(REG_SPI_ADDRESS_HIGH, (uint8_t)(address >> 16));
    spi_count(ram_read_u16(RAM_SPI_COMMAND_COUNT));
    spi_trigger_and_wait();

    register_write(REG_SPI_TRANSFER_FLAGS, register_read(REG_SPI_TRANSFER_FLAGS) & 0xefu);
    register_write(REG_SPI_TRANSFER_FLAGS, register_read(REG_SPI_TRANSFER_FLAGS) & 0xdfu);
    register_write(REG_SPI_TRANSFER_FLAGS, register_read(REG_SPI_TRANSFER_FLAGS) & 0xbfu);
    register_write(REG_SPI_TRANSFER_FLAGS, register_read(REG_SPI_TRANSFER_FLAGS) & 0x7fu);
}

/* Complete helper, body [0xe824, 0xe82e). Exact command-write order. */
void flash_timer_stop(void)
{
    register_write(REG_FLASH_TIMER_CONTROL, 4);
    register_write(REG_FLASH_TIMER_CONTROL, 2);
}

/* Complete routine, body [0xe457, 0xe473). The argument units and physical
 * timer frequency are not recovered. R7 selects CC10's low bits; R4:R5
 * supplies the reload word.
 */
void flash_timer_start(uint8_t timer_selector, uint16_t reload)
{
    flash_timer_stop();
    register_write(REG_FLASH_TIMER_MODE, (register_read(REG_FLASH_TIMER_MODE) & 0xf8u) | timer_selector);
    register_write(REG_FLASH_TIMER_RELOAD_HIGH, (uint8_t)(reload >> 8));
    register_write(REG_FLASH_TIMER_RELOAD_LOW, (uint8_t)reload);
    register_write(REG_FLASH_TIMER_CONTROL, 1);
}

/* Complete routine, body [0xde8e, 0xdec0). Polls SPI Read Status (0x05),
 * testing the received byte at XDATA 0x7000 bit 0. Timer status CC11.1 ends
 * the operation with R7=0. Ready status stops the timer and returns R7=1.
 * timeout_argument*0x5a-1 is a timer reload expression, not a duration claim.
 */
uint8_t flash_wait_ready(uint8_t timeout_argument)
{
    uint16_t reload = (uint16_t)((uint16_t)timeout_argument * 0x5au - 1u);
    flash_timer_start(5, reload);

    for (;;) {
        /* 0xb7bf + 0xb80d zero the address and set transfer count to one. */
        ram_write_u32(RAM_SPI_COMMAND_ADDRESS, 0);
        ram_write_u16(RAM_SPI_COMMAND_COUNT, 1);
        spi_execute_command(0x05, 0);

        if ((register_read(RAM_FLASH_RECEIVE_BUFFER) & 1u) == 0) {
            flash_timer_stop();
            return 1;
        }
        if ((register_read(REG_FLASH_TIMER_CONTROL) & 2u) != 0)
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
uint8_t flash_program_pages(uint32_t raw_flash_address)
{
    ram_write_u32(RAM_PROGRAM_ADDRESS, raw_flash_address);
    uint16_t buffer_offset = 0;

    for (;;) {
        spi_clear_command_parameters();
        spi_execute_command(0x06, 0);

        /* Helper 0xb83a sets C8AD.0 and returns DPTR=C8AE. */
        register_write(REG_SPI_TRANSFER_FLAGS, (register_read(REG_SPI_TRANSFER_FLAGS) & 0xfeu) | 1u);
        register_write(REG_SPI_BUFFER_OFFSET_HIGH, (uint8_t)(buffer_offset >> 8));
        register_write(REG_SPI_BUFFER_OFFSET_LOW, (uint8_t)buffer_offset);
        spi_prepare_page_program();

        uint16_t remaining = ram_read_u16(RAM_PROGRAM_REMAINING);
        uint8_t chunk_limit = RAM8(RAM_PROGRAM_CHUNK_LIMIT);
        if (remaining > chunk_limit) {
            spi_count(chunk_limit);
            uint32_t next_address = ram_read_u32(RAM_PROGRAM_ADDRESS) + chunk_limit;
            ram_write_u32(RAM_PROGRAM_ADDRESS, next_address);
            ram_write_u16(RAM_PROGRAM_REMAINING, (uint16_t)(remaining - chunk_limit));
            buffer_offset = (uint16_t)(buffer_offset + chunk_limit);
        } else {
            spi_count(remaining);
            ram_write_u16(RAM_PROGRAM_REMAINING, 0);
        }

        spi_trigger_and_wait();
        if (flash_wait_ready(1) == 0)
            return 0;
        if (ram_read_u16(RAM_PROGRAM_REMAINING) == 0)
            return 1;
    }
}
