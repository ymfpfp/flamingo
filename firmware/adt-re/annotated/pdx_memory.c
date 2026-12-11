#include "pdx_memory.h"

/* Bank 0, CPU/body 0x0b04..0x0b1e, file 0x0b08..0x0b22.
 * MOV SFR93,R3; DEC SFR93; ANL SFR93,#0x7f precede the memory access.
 * CJNE R3,#0x80 sets carry exactly when R3 < 0x80. JNC selects MOVC.
 */
uint8_t pdx_paged_read_0b04(struct pdx_memory_bus *bus,
                           uint8_t r3_tag, uint16_t r2_r1)
{
    uint8_t value;
    bus->sfr93 = r3_tag;
    bus->sfr93 = (uint8_t)(bus->sfr93 - 1u);
    bus->sfr93 = (uint8_t)(bus->sfr93 & 0x7fu);
    if (r3_tag < 0x80u) {
        value = bus->read_xdata_dptr(bus->context, bus->sfr93, r2_r1);
    } else {
        /* CLR A; MOVC A,@A+DPTR uses the unmodified DPTR address. */
        value = bus->read_code_dptr(bus->context, bus->sfr93, r2_r1);
    }
    bus->sfr93 = 0;
    return value;
}

/* Bank 0, CPU/body 0x0b1f..0x0b33, file 0x0b23..0x0b37.
 * The high-tag path skips MOVX, but still sets SFR93 and restores zero.
 * The accumulator supplies the write byte. SFR operations preserve it.
 */
void pdx_paged_write_0b1f(struct pdx_memory_bus *bus,
                         uint8_t r3_tag, uint16_t r2_r1, uint8_t accumulator)
{
    bus->sfr93 = r3_tag;
    bus->sfr93 = (uint8_t)(bus->sfr93 - 1u);
    bus->sfr93 = (uint8_t)(bus->sfr93 & 0x7fu);
    if (r3_tag < 0x80u) {
        bus->write_xdata_dptr(bus->context, bus->sfr93, r2_r1, accumulator);
    }
    bus->sfr93 = 0;
}

/* Bank 0, CPU/body 0x0c0b..0x0c28, file 0x0c0f..0x0c2c.
 * Each CJNE sets carry for an unsigned less-than comparison.
 * The final JC delegates tags 2..0xfd to the paged helper.
 */
uint8_t pdx_generic_read_0c0b(struct pdx_memory_bus *bus,
                             uint8_t r3_tag, uint16_t r2_r1)
{
    if (r3_tag == 1u) {
        return bus->read_xdata_dptr(bus->context, bus->sfr93, r2_r1);
    }
    if (r3_tag < 1u) {
        return bus->read_idata_r1(bus->context, (uint8_t)r2_r1);
    }
    if (r3_tag == 0xfeu) {
        return bus->read_xdata_r1(bus->context, bus->sfr93, (uint8_t)r2_r1);
    }
    if (r3_tag < 0xfeu) {
        return pdx_paged_read_0b04(bus, r3_tag, r2_r1);
    }
    /* Tag 0xff: CLR A; MOVC A,@A+DPTR. SFR93 remains unchanged. */
    return bus->read_code_dptr(bus->context, bus->sfr93, r2_r1);
}

/* Bank 0, CPU/body 0x0c29..0x0c3f, file 0x0c2d..0x0c43.
 * The final JNC branches directly to RET for tag 0xff. No write occurs.
 */
void pdx_generic_write_0c29(struct pdx_memory_bus *bus,
                           uint8_t r3_tag, uint16_t r2_r1, uint8_t accumulator)
{
    if (r3_tag == 1u) {
        bus->write_xdata_dptr(bus->context, bus->sfr93, r2_r1, accumulator);
        return;
    }
    if (r3_tag < 1u) {
        bus->write_idata_r1(bus->context, (uint8_t)r2_r1, accumulator);
        return;
    }
    if (r3_tag == 0xfeu) {
        bus->write_xdata_r1(bus->context, bus->sfr93,
                            (uint8_t)r2_r1, accumulator);
        return;
    }
    if (r3_tag < 0xfeu) {
        pdx_paged_write_0b1f(bus, r3_tag, r2_r1, accumulator);
    }
}
