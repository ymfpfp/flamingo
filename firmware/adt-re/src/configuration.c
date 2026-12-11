#include "configuration.h"

enum {
    CONFIG_BYTES = 128,
    CONFIG_MAGIC_OFFSET = 126,
    CONFIG_CHECKSUM_OFFSET = 127,
    CONFIG_OPTIONS_OFFSET = 125,
    CONFIG_MAX_ATTEMPTS = 6,
    CONFIG_MAGIC = 0x5a,
    ERASED_BYTE = 0xff,

    SPI_COMMAND_ADDRESS = 0x0add,
    SPI_COMMAND_COUNT = 0x0ae1,
    GPIO_BIT3_VALUE = 0xc655,
    GPIO_BIT3_CONTROL = 0xc65a,
    CONTROLLER_POLICY_GATE = 0xcc35,
    CONFIG_FINISH_CONTROL = 0x905f
};

static uint8_t read_byte(struct configuration_bus *bus, uint16_t address)
{
    return bus->read8(bus->context, address);
}

static void write_byte(struct configuration_bus *bus, uint16_t address,
                        uint8_t value)
{
    bus->write8(bus->context, address, value);
}

static void change_bits(struct configuration_bus *bus, uint16_t address,
                         uint8_t clear_mask, uint8_t set_mask)
{
    uint8_t value = read_byte(bus, address);
    write_byte(bus, address, (uint8_t)((value & (uint8_t)~clear_mask) | set_mask));
}

static void store_command_address(struct configuration_bus *bus,
                                   uint32_t address)
{
    for (uint8_t byte = 0; byte < 4; ++byte) {
        uint8_t shift = (uint8_t)(24u - byte * 8u);
        write_byte(bus, (uint16_t)(SPI_COMMAND_ADDRESS + byte),
                   (uint8_t)(address >> shift));
    }
}

bool configuration_read_candidate(struct configuration_bus *bus,
                                   uint8_t attempt)
{
    uint8_t table = read_byte(bus, CONFIG_TABLE_SELECTOR);
    if (table > 1)
        return false;

    uint32_t address = table == 1 ? CONFIG_BYTES : 0;
    if (attempt >= 3)
        address += 0x20000u;

    store_command_address(bus, address);
    write_byte(bus, SPI_COMMAND_COUNT, 0);
    write_byte(bus, SPI_COMMAND_COUNT + 1, CONFIG_BYTES);
    bus->execute_spi_command(bus->context, 0x03, 0x03);
    return true;
}

static void install_defaults(struct configuration_bus *bus)
{
    /* The order matches the original writes. The boolean defaults are one;
     * all packed two-bit fields default to three, and the four-bit field to F. */
    static const uint16_t boolean_fields[] = {
        CONFIG_OPTION_BIT0, CONFIG_CONTROLLER_POLICY, CONFIG_GPIO_BIT3_POLICY,
        CONFIG_OPTION_BIT3, CONFIG_OPTION_BIT4, CONFIG_FEATURE_ACTIONS_INHIBITED,
        CONFIG_OPTION_BIT6, CONFIG_OPTION_BIT7
    };
    static const uint16_t two_bit_fields[] = {
        CONFIG_TWO_BIT_FIELD0, CONFIG_TWO_BIT_FIELD1, CONFIG_TWO_BIT_FIELD2,
        CONFIG_TWO_BIT_FIELD3, CONFIG_TWO_BIT_FIELD4
    };

    write_byte(bus, CONFIG_TABLE_SELECTOR, 0);
    for (unsigned i = 0; i < sizeof boolean_fields / sizeof *boolean_fields; ++i)
        write_byte(bus, boolean_fields[i], 1);
    write_byte(bus, CONFIG_FOUR_BIT_FIELD, 0x0f);
    for (unsigned i = 0; i < sizeof two_bit_fields / sizeof *two_bit_fields; ++i)
        write_byte(bus, two_bit_fields[i], 3);
}

static bool buffered_table_is_valid(struct configuration_bus *bus)
{
    if (read_byte(bus, CONFIG_BUFFER + CONFIG_MAGIC_OFFSET) != CONFIG_MAGIC)
        return false;

    uint8_t checksum = 0;
    /* The marker at offset 126 participates in the checksum. Offsets 0..3
     * do not. The checksum byte itself is outside this sum. */
    for (uint16_t offset = 4; offset < CONFIG_CHECKSUM_OFFSET; ++offset)
        checksum = (uint8_t)(checksum + read_byte(bus, CONFIG_BUFFER + offset));

    return read_byte(bus, CONFIG_BUFFER + CONFIG_CHECKSUM_OFFSET) == checksum;
}

static void copy_block(struct configuration_bus *bus, uint8_t source_offset,
                         uint16_t destination, uint8_t length,
                         uint8_t erased_replacement)
{
    for (uint8_t index = 0; index < length; ++index) {
        /* The compiler helper stores its input in XDATA scratch. An erased
         * byte is replaced there, not in the original configuration buffer. */
        uint8_t value = read_byte(bus, CONFIG_BUFFER + source_offset + index);
        write_byte(bus, CONFIG_COPY_SCRATCH, value);
        if (read_byte(bus, CONFIG_COPY_SCRATCH) == ERASED_BYTE)
            write_byte(bus, CONFIG_COPY_SCRATCH, erased_replacement);
        value = read_byte(bus, CONFIG_COPY_SCRATCH);
        write_byte(bus, (uint16_t)(destination + index), value);
    }
}

static void copy_optional_pair(struct configuration_bus *bus,
                                uint8_t source_offset, uint16_t destination)
{
    if (read_byte(bus, CONFIG_BUFFER + source_offset) == ERASED_BYTE &&
        read_byte(bus, CONFIG_BUFFER + source_offset + 1) == ERASED_BYTE)
        return;

    write_byte(bus, destination, read_byte(bus, CONFIG_BUFFER + source_offset));
    write_byte(bus, destination + 1,
               read_byte(bus, CONFIG_BUFFER + source_offset + 1));
}

static void decode_buffered_table(struct configuration_bus *bus)
{
    /* These five destination ranges are runtime configuration storage. Their
     * user-facing meanings are not established, so names do not invent USB
     * descriptor types or serial-number semantics. */
    copy_block(bus, 0x04, 0x045d, 20, 0);
    copy_block(bus, 0x18, 0x0472, 36, 0);
    if (read_byte(bus, CONFIG_BUFFER + 0x3c) != ERASED_BYTE)
        copy_block(bus, 0x3c, 0x01bd, 8, ' ');
    copy_block(bus, 0x44, 0x0497, 32, 0);
    if (read_byte(bus, CONFIG_BUFFER + 0x64) != ERASED_BYTE)
        copy_block(bus, 0x64, 0x01c5, 16, ' ');

    copy_optional_pair(bus, 0x74, 0x0453);
    copy_optional_pair(bus, 0x76, 0x0455);
    copy_optional_pair(bus, 0x78, 0x0457);

    static const uint16_t option_fields[] = {
        CONFIG_OPTION_BIT0, CONFIG_CONTROLLER_POLICY, CONFIG_GPIO_BIT3_POLICY,
        CONFIG_OPTION_BIT3, CONFIG_OPTION_BIT4, CONFIG_FEATURE_ACTIONS_INHIBITED,
        CONFIG_OPTION_BIT6, CONFIG_OPTION_BIT7
    };
    for (uint8_t bit = 0; bit < 8; ++bit) {
        uint8_t options = read_byte(bus, CONFIG_BUFFER + CONFIG_OPTIONS_OFFSET);
        write_byte(bus, option_fields[bit], (uint8_t)((options >> bit) & 1u));
    }

    uint8_t fields = read_byte(bus, CONFIG_BUFFER + 0x7a);
    write_byte(bus, CONFIG_FOUR_BIT_FIELD, fields & 0x0fu);
    fields = read_byte(bus, CONFIG_BUFFER + 0x7a);
    write_byte(bus, CONFIG_TWO_BIT_FIELD0, (fields >> 4) & 3u);
    fields = read_byte(bus, CONFIG_BUFFER + 0x7a);
    write_byte(bus, CONFIG_TWO_BIT_FIELD1, (fields >> 6) & 3u);

    fields = read_byte(bus, CONFIG_BUFFER + 0x7b);
    write_byte(bus, CONFIG_TWO_BIT_FIELD2, fields & 3u);
    fields = read_byte(bus, CONFIG_BUFFER + 0x7b);
    write_byte(bus, CONFIG_TWO_BIT_FIELD3, (fields >> 2) & 3u);
    fields = read_byte(bus, CONFIG_BUFFER + 0x7b);
    write_byte(bus, CONFIG_TWO_BIT_FIELD4, (fields >> 4) & 3u);
    change_bits(bus, CONFIG_LOADED_STATUS, 0, 1);
}

static void apply_controller_policy(struct configuration_bus *bus)
{
    /* Complete helper at CPU E52E..E546. These names describe the observed
     * register effects; the complete hardware mode meaning is unresolved. */
    change_bits(bus, 0xc6bd, 0x01, 0);
    change_bits(bus, 0xc801, 0x20, 0x20);
    write_byte(bus, 0xcc33, 4);
    change_bits(bus, 0xcc34, 0x04, 0);
}

static void apply_options(struct configuration_bus *bus)
{
    /* Both successful parsing and exhausted retries execute this shared exit.
     * These assignments deliberately override the decoded option bit 7 and
     * two-bit field 2's low bit. */
    change_bits(bus, CONFIG_TWO_BIT_FIELD2, 0, 1);
    write_byte(bus, CONFIG_OPTION_BIT7, 1);

    uint8_t actions_inhibited = read_byte(bus, CONFIG_FEATURE_ACTIONS_INHIBITED);
    write_byte(bus, CONFIG_FEATURE_ACTION_MASK, actions_inhibited ? 0 : 0x3f);

    if (read_byte(bus, CONFIG_GPIO_BIT3_POLICY) == 0) {
        change_bits(bus, GPIO_BIT3_VALUE, 0x08, 0x08);
        change_bits(bus, GPIO_BIT3_CONTROL, 0x08, 0x08);
    } else {
        change_bits(bus, GPIO_BIT3_CONTROL, 0x08, 0);
    }

    uint8_t controller_policy = read_byte(bus, CONFIG_CONTROLLER_POLICY);
    if (controller_policy == 0 || actions_inhibited == 0)
        change_bits(bus, CONTROLLER_POLICY_GATE, 0x04, 0x04);
    else
        change_bits(bus, CONTROLLER_POLICY_GATE, 0x04, 0);

    if (controller_policy == 0)
        apply_controller_policy(bus);
    if ((read_byte(bus, CONFIG_FEATURE_ACTION_MASK) & 1u) != 0)
        bus->configure_feature_zero(bus->context);
    if ((read_byte(bus, CONFIG_FEATURE_ACTION_MASK) & 4u) != 0)
        bus->configure_feature_two(bus->context);
    change_bits(bus, CONFIG_FINISH_CONTROL, 0x10, 0);
}

void configuration_load(struct configuration_bus *bus)
{
    install_defaults(bus);
    write_byte(bus, CONFIG_ATTEMPT, 0);

    while (read_byte(bus, CONFIG_ATTEMPT) < CONFIG_MAX_ATTEMPTS) {
        uint8_t attempt = read_byte(bus, CONFIG_ATTEMPT);
        if (configuration_read_candidate(bus, attempt) && buffered_table_is_valid(bus)) {
            decode_buffered_table(bus);
            break;
        }
        write_byte(bus, CONFIG_ATTEMPT, (uint8_t)(read_byte(bus, CONFIG_ATTEMPT) + 1u));
    }
    apply_options(bus);
}
