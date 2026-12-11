#ifndef FIRMWARE_STARTUP_H
#define FIRMWARE_STARTUP_H

#include <stdint.h>

/* These callbacks represent the original memory instructions. CODE, IDATA,
 * DPTR-addressed XDATA, and indirect XDATA remain distinct address spaces.
 * A generic-pointer write uses the tag rules documented in pdx_memory.c.
 * The indirect-XDATA callback retains responsibility for the P2/page bits.
 * The interface describes memory effects rather than the original C ABI.
 */
struct firmware_startup_bus {
    void *context;
    uint8_t (*read_code)(void *context, uint16_t address);
    uint8_t (*read_idata)(void *context, uint8_t address);
    void (*write_idata)(void *context, uint8_t address, uint8_t value);
    void (*write_xdata)(void *context, uint16_t address, uint8_t value);
    void (*write_xdata_indirect)(void *context, uint8_t address, uint8_t value);
    void (*write_generic)(void *context, uint8_t tag,
                          uint16_t address, uint8_t value);
    void (*write_sfr)(void *context, uint8_t address, uint8_t value);
};

/* This entry clears IDATA, configures the stack and bank, initializes global
 * data, and enters the application's main function. Temporary CPU registers,
 * instruction flags, and writes made by the CPU call stack are not modeled.
 */
void firmware_reset(struct firmware_startup_bus *bus);
void firmware_initialize_runtime(struct firmware_startup_bus *bus);

/* Complete compiler-format decoder. firmware_reset uses the equivalent named
 * constants below instead of interpreting the original encoded initializer.
 * table_address is a 16-bit CODE address. A zero header terminates the stream.
 * This is the exact image decoder, not a bounds-checked file format parser.
 */
void firmware_apply_initialization_stream(struct firmware_startup_bus *bus,
                                           uint16_t table_address);

/* The application entry at CPU 0x1fe7 is recovered in main.c. */
void firmware_main(void);

#endif
