#ifndef PDX_CONFIGURATION_H
#define PDX_CONFIGURATION_H

#include <stdbool.h>
#include <stdint.h>

/* Byte-exact configuration decoding from the PDX image. Values whose hardware
 * purpose remains unknown use their source bit or field position as the name.
 * The numeric values here are XDATA addresses, not structure offsets. */
enum configuration_location {
    CONFIG_TABLE_SELECTOR = 0x0213,
    CONFIG_ATTEMPT = 0x0ab3,
    CONFIG_COPY_SCRATCH = 0x0ab4,
    CONFIG_BUFFER = 0x7000,
    CONFIG_LOADED_STATUS = 0x07f7,

    CONFIG_OPTION_BIT0 = 0x0b2f,
    CONFIG_CONTROLLER_POLICY = 0x0b28, /* Source option bit 1. */
    CONFIG_GPIO_BIT3_POLICY = 0x0b29, /* Source option bit 2. */
    CONFIG_OPTION_BIT3 = 0x0b35,
    CONFIG_OPTION_BIT4 = 0x0b2a,
    CONFIG_FEATURE_ACTIONS_INHIBITED = 0x0b2b, /* Source option bit 5. */
    CONFIG_OPTION_BIT6 = 0x0b2c,
    CONFIG_OPTION_BIT7 = 0x0b2d, /* Always forced to one at the shared exit. */
    CONFIG_FOUR_BIT_FIELD = 0x0b2e,
    CONFIG_TWO_BIT_FIELD0 = 0x0b33,
    CONFIG_TWO_BIT_FIELD1 = 0x0b34,
    CONFIG_TWO_BIT_FIELD2 = 0x0b30, /* Bit zero is always forced on. */
    CONFIG_TWO_BIT_FIELD3 = 0x0b31,
    CONFIG_TWO_BIT_FIELD4 = 0x0b32,
    CONFIG_FEATURE_ACTION_MASK = 0x0b36
};

struct configuration_bus {
    void *context;
    uint8_t (*read8)(void *context, uint16_t address);
    void (*write8)(void *context, uint16_t address, uint8_t value);

    /* Represents the existing SPI command engine. It reads the big-endian
     * command address at 0x0add and count at 0x0ae1. Opcode 03, mode 03 reads
     * 128 bytes into the controller's buffer at XDATA 0x7000.
     * The callback is an unresolved dependency, not an invented firmware call.
     * Original target: bank zero CPU 0xbd0b. */
    void (*execute_spi_command)(void *context, uint8_t opcode, uint8_t mode);

    /* These preserve the two conditional call edges from the original loader.
     * Their full behavior is outside this module. Original targets are bank
     * zero 0xdb30 and bank one 0xecd9, respectively. A callback can update
     * XDATA, so the caller rereads the action mask before the second test. */
    void (*configure_feature_zero)(void *context);
    void (*configure_feature_two)(void *context);
};

/* Complete configuration reader: bank zero CPU 0xda7e..0xdab9.
 * Attempts 0..2 read the primary copy; attempts 3..5 read the alternate copy
 * at +0x20000. Table selector zero uses offset zero; selector one uses 0x80.
 * Other selectors fail before any command. Attempt values above five follow
 * the same alternate-copy path because the original reader has no upper bound.
 * The loader itself bounds the attempt index to 0..5. */
bool configuration_read_candidate(struct configuration_bus *bus,
                                   uint8_t attempt);

/* Complete loader, decoder, defaults and hardware policy: bank zero CPU
 * 0x928d..0x9503. The initial table selector is always zero. Six failed reads
 * leave the defaults in place. A valid table sets CONFIG_LOADED_STATUS bit 0.
 * The routine does not clear an old loaded-status bit before its attempts.
 * Compiler register/IDATA scratch effects are outside this XDATA-level API. */
void configuration_load(struct configuration_bus *bus);

#endif
