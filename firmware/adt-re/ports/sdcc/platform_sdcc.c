#include "platform.h"

/* Physical, page-zero MMIO. All target translation units use --stack-auto
 * so multi-argument calls have one consistent SDCC calling convention.
 * Do not substitute these for the separate paged-memory bus operations.
 */
uint8_t register_read(uint16_t address)
{
    return firmware_xdata[address];
}

void register_write(uint16_t address, uint8_t value)
{
    firmware_xdata[address] = value;
}
