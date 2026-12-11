#include "memory.h"

/* Bank 0, CPU/body 0x0b04..0x0b1e, file 0x0b08..0x0b22.
 * MOV SFR93,R3; DEC SFR93; ANL SFR93,#0x7f precede the memory access.
 * CJNE R3,#0x80 sets carry exactly when R3 < 0x80. JNC selects MOVC.
 */
uint8_t memory_read_paged(struct firmware_memory_bus *bus,
                           uint8_t space_tag, uint16_t address)
{
    uint8_t value;
    bus->sfr93 = space_tag;
    bus->sfr93 = (uint8_t)(bus->sfr93 - 1u);
    bus->sfr93 = (uint8_t)(bus->sfr93 & 0x7fu);
    if (space_tag < 0x80u) {
        value = bus->read_xdata_dptr(bus->context, bus->sfr93, address);
    } else {
        /* CLR A; MOVC A,@A+DPTR uses the unmodified DPTR address. */
        value = bus->read_code_dptr(bus->context, bus->sfr93, address);
    }
    bus->sfr93 = 0;
    return value;
}

/* Bank 0, CPU/body 0x0b1f..0x0b33, file 0x0b23..0x0b37.
 * The high-tag path skips MOVX, but still sets SFR93 and restores zero.
 * The accumulator supplies the write byte. SFR operations preserve it.
 */
void memory_write_paged(struct firmware_memory_bus *bus,
                         uint8_t space_tag, uint16_t address, uint8_t accumulator)
{
    bus->sfr93 = space_tag;
    bus->sfr93 = (uint8_t)(bus->sfr93 - 1u);
    bus->sfr93 = (uint8_t)(bus->sfr93 & 0x7fu);
    if (space_tag < 0x80u) {
        bus->write_xdata_dptr(bus->context, bus->sfr93, address, accumulator);
    }
    bus->sfr93 = 0;
}

/* Bank 0, CPU/body 0x0c0b..0x0c28, file 0x0c0f..0x0c2c.
 * Each CJNE sets carry for an unsigned less-than comparison.
 * The final JC delegates tags 2..0xfd to the paged helper.
 */
uint8_t memory_read_generic(struct firmware_memory_bus *bus,
                             uint8_t space_tag, uint16_t address)
{
    if (space_tag == 1u) {
        return bus->read_xdata_dptr(bus->context, bus->sfr93, address);
    }
    if (space_tag < 1u) {
        return bus->read_idata_r1(bus->context, (uint8_t)address);
    }
    if (space_tag == 0xfeu) {
        return bus->read_xdata_r1(bus->context, bus->sfr93, (uint8_t)address);
    }
    if (space_tag < 0xfeu) {
        return memory_read_paged(bus, space_tag, address);
    }
    /* Tag 0xff: CLR A; MOVC A,@A+DPTR. SFR93 remains unchanged. */
    return bus->read_code_dptr(bus->context, bus->sfr93, address);
}

/* Bank 0, CPU/body 0x0c29..0x0c3f, file 0x0c2d..0x0c43.
 * The final JNC branches directly to RET for tag 0xff. No write occurs.
 */
void memory_write_generic(struct firmware_memory_bus *bus,
                           uint8_t space_tag, uint16_t address, uint8_t accumulator)
{
    if (space_tag == 1u) {
        bus->write_xdata_dptr(bus->context, bus->sfr93, address, accumulator);
        return;
    }
    if (space_tag < 1u) {
        bus->write_idata_r1(bus->context, (uint8_t)address, accumulator);
        return;
    }
    if (space_tag == 0xfeu) {
        bus->write_xdata_r1(bus->context, bus->sfr93,
                            (uint8_t)address, accumulator);
        return;
    }
    if (space_tag < 0xfeu) {
        memory_write_paged(bus, space_tag, address, accumulator);
    }
}
