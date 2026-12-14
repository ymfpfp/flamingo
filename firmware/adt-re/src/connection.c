#include "connection.h"

enum {
    PORT_PHASE_STRIDE = 0x22,
    WORK_STATE_STRIDE = 9,
    POWER_REENABLE_TICK = 0x15,
    POWER_CYCLE_END_TICK = 0x18,
    CONTROLLER_ABSENT_END_TICK = 0x1d,
    MAX_DISCOVERY_RETRIES = 3,
    NO_PHASE_UPDATE = 0xff,
    CONNECTION_CONTROLLER_SETUP = 0xb432,
    CONNECTION_CONTROLLER_READY = 0xe765,
    CONTROLLER_SETUP_FIELD_MASK = 0x07,
    CONTROLLER_REQUIRED_SETUP_VALUE = 0x07,
    CONTROLLER_READY_FLAG = 0x02,
    CONNECTION_GPIO_LATCH = 0xc659,
    CONNECTION_FEATURE_CONTROL = 0xca06,
    GLOBAL_EVENT_REQUEST_RESTART = 0x12
};

static uint8_t read_byte(struct connection_bus *bus, uint16_t address)
{
    return bus->read8(bus->context, address);
}

static void write_byte(struct connection_bus *bus, uint16_t address,
                        uint8_t value)
{
    bus->write8(bus->context, address, value);
}

static void set_bits(struct connection_bus *bus, uint16_t address, uint8_t bits)
{
    write_byte(bus, address, (uint8_t)(read_byte(bus, address) | bits));
}

static uint16_t work_state_address(uint8_t logical_index)
{
    /* The original nine-byte-table helper discards MUL's high byte before
     * adding the table base. Preserve that wrap even for invalid large counts. */
    return CONNECTION_WORK_TABLE + (uint8_t)(logical_index * WORK_STATE_STRIDE);
}

static uint16_t port_phase_address(uint8_t physical_port)
{
    return (uint16_t)(CONNECTION_PORT_PHASE_TABLE + physical_port * PORT_PHASE_STRIDE);
}

static uint16_t selected_phase_address(struct connection_bus *bus)
{
    return port_phase_address(read_byte(bus, CONNECTION_SELECTED_PORT));
}

static void write_selected_phase(struct connection_bus *bus, uint8_t phase)
{
    write_byte(bus, selected_phase_address(bus), phase);
}

static void request_cleanup(struct connection_bus *bus)
{
    write_byte(bus, CONNECTION_CLEANUP_REQUEST, 1);
    bus->cleanup_connections(bus->context);
}

static bool controller_is_available(struct connection_bus *bus)
{
    /* Complete firmware availability check at E255..E277; result is R7.
     * Preserve the early returns and register-read order of the original.
     */
    if (read_byte(bus, CONNECTION_ENUMERATION_INHIBIT) != 0)
        return false;

    /* D5E6 initializes the B432 field with:
     *     B432 = (B432 & 0xf8) | 0x07;
     * This check requires the same three-bit value before proceeding.
     * "Setup" describes that relationship. The individual bits are not
     * established link-width, power-good, or link-trained indicators.
     */
    uint8_t setup_control = read_byte(bus, CONNECTION_CONTROLLER_SETUP);
    uint8_t setup_field = setup_control & CONTROLLER_SETUP_FIELD_MASK;
    if (setup_field != CONTROLLER_REQUIRED_SETUP_VALUE)
        return false;

    /* The firmware also requires E765 bit 1. This is a separate condition
     * from the B432 setup field; its full hardware meaning is unresolved.
     * A true result permits the caller's recovery/discovery path to continue.
     */
    uint8_t readiness_flags = read_byte(bus, CONNECTION_CONTROLLER_READY);
    return (readiness_flags & CONTROLLER_READY_FLAG) != 0;
}

static bool all_connections_are_ready(struct connection_bus *bus)
{
    uint8_t index = 0;
    uint8_t count;
    for (;;) {
        count = read_byte(bus, CONNECTION_DISCOVERED_COUNT);
        if (index >= count)
            break;
        if (read_byte(bus, work_state_address(index)) != CONNECTION_WORK_COMPLETE)
            break;
        uint8_t physical_port = read_byte(bus, CONNECTION_PORT_MAP + index);
        if (read_byte(bus, port_phase_address(physical_port)) != CONNECTION_PHASE_READY)
            break;
        ++index;
    }
    return index == count;
}

static bool poll_connection(struct connection_bus *bus, uint8_t index)
{
    uint8_t physical_port = read_byte(bus, CONNECTION_PORT_MAP + index);
    write_byte(bus, CONNECTION_SELECTED_PORT, physical_port);
    uint8_t phase = read_byte(bus, port_phase_address(physical_port));

    if (read_byte(bus, work_state_address(index)) == CONNECTION_WORK_STOPPED)
        return false;

    uint8_t result;
    switch (phase) {
    case CONNECTION_PHASE_PROBE:
        result = bus->poll_probe_phase(bus->context);
        if (result != NO_PHASE_UPDATE)
            write_selected_phase(bus, result);
        break;

    case CONNECTION_PHASE_WAIT_RETRY:
        if (bus->poll_ready_flag(bus->context) == 0)
            write_selected_phase(bus, CONNECTION_PHASE_CHECK);
        break;

    case CONNECTION_PHASE_RESTART:
        if (bus->poll_ready_flag(bus->context) == 0) {
            bus->begin_port_transition(bus->context, 1);
            bus->apply_port_transition(bus->context);
            write_selected_phase(bus, CONNECTION_PHASE_ATTACH);
            write_byte(bus, work_state_address(index), CONNECTION_WORK_PENDING);
        }
        break;

    case CONNECTION_PHASE_CHECK:
        if (bus->poll_check_phase(bus->context) == 0)
            write_selected_phase(bus, CONNECTION_PHASE_ATTACH);
        else
            write_byte(bus, work_state_address(index), CONNECTION_WORK_STOPPED);
        break;

    case CONNECTION_PHASE_ATTACH:
        result = bus->poll_ready_flag(bus->context);
        if (result == 1) {
            write_byte(bus, work_state_address(index), CONNECTION_WORK_COMPLETE);
            if (bus->initialize_endpoint(bus->context, index) == 0) {
                write_selected_phase(bus, CONNECTION_PHASE_FAILED);
                write_byte(bus, work_state_address(index), CONNECTION_WORK_STOPPED);
            } else {
                write_selected_phase(bus, CONNECTION_PHASE_READY);
            }

            if ((uint8_t)(read_byte(bus, CONNECTION_DISCOVERED_COUNT) - 1u) == index) {
                write_byte(bus, CONNECTION_ACTIVITY, 0);
                if (all_connections_are_ready(bus)) {
                    write_byte(bus, CONNECTION_READY_COUNT,
                               read_byte(bus, CONNECTION_DISCOVERED_COUNT));
                    bus->complete_connection_group(bus->context);
                    bus->publish_connection_group(bus->context);
                    return true;
                }
            }
        } else if (result == NO_PHASE_UPDATE) {
            request_cleanup(bus);
        }
        break;

    default:
        break;
    }
    return false;
}

static bool all_work_items_are_terminal(struct connection_bus *bus)
{
    uint8_t terminal_count = 0;
    uint8_t index = 0;
    uint8_t count;
    for (;;) {
        count = read_byte(bus, CONNECTION_DISCOVERED_COUNT);
        if (index >= count)
            break;
        uint8_t state = read_byte(bus, work_state_address(index));
        if (state == CONNECTION_WORK_STOPPED || state == CONNECTION_WORK_COMPLETE)
            ++terminal_count;
        ++index;
    }
    return terminal_count == count;
}

uint8_t connection_poll_recovery(struct connection_bus *bus)
{
    write_byte(bus, CONNECTION_RECOVERY_TICKS,
               (uint8_t)(read_byte(bus, CONNECTION_RECOVERY_TICKS) + 1u));

    if (read_byte(bus, CONNECTION_POWER_CYCLE_REQUEST) != 0) {
        write_byte(bus, CONNECTION_POWER_CYCLE_REQUEST, 0);
        write_byte(bus, CONNECTION_POWER_CYCLE_ACTIVE, 1);
        bus->set_gpio_enabled(bus->context, false);
    }

    if (read_byte(bus, CONNECTION_POWER_CYCLE_ACTIVE) != 0) {
        if (read_byte(bus, CONNECTION_RECOVERY_TICKS) == POWER_REENABLE_TICK) {
            bus->set_gpio_enabled(bus->context, true);
            return 0;
        }
        if (read_byte(bus, CONNECTION_RECOVERY_TICKS) < POWER_CYCLE_END_TICK)
            return 0;
        write_byte(bus, CONNECTION_POWER_CYCLE_ACTIVE, 0);
    }

    if (read_byte(bus, CONNECTION_PORT_PHASE_TABLE) == CONNECTION_PHASE_RESET_ENGINE) {
        bus->delay_timer(bus->context, 4, 0x012b);
        bus->reset_connection_engine(bus->context);
        bus->set_discovery_mode(bus->context, 1);
        set_bits(bus, CONNECTION_GPIO_LATCH, 1);
        write_byte(bus, CONNECTION_PORT_PHASE_TABLE, 0);
        bus->delay_timer(bus->context, 4, 0x03e7);
    }

    if (!controller_is_available(bus)) {
        if (read_byte(bus, CONNECTION_RECOVERY_TICKS) == 10)
            write_byte(bus, CONNECTION_POWER_CYCLE_REQUEST, 1);
        else if (read_byte(bus, CONNECTION_RECOVERY_TICKS) == 5)
            request_cleanup(bus);

        if (read_byte(bus, CONNECTION_RECOVERY_TICKS) < CONTROLLER_ABSENT_END_TICK)
            return 0;
        write_byte(bus, CONNECTION_ACTIVITY, 0);
        return 1;
    }

    if (read_byte(bus, CONNECTION_DISCOVERED_COUNT) == 0) {
        bus->prepare_discovery(bus->context);
        if ((read_byte(bus, CONNECTION_FEATURE_ACTIONS) & 8u) != 0)
            set_bits(bus, CONNECTION_FEATURE_CONTROL, 0x10);

        if (bus->enumerate_connections(bus->context, 1, 0) != 0) {
            write_byte(bus, CONNECTION_ENUMERATION_INHIBIT, 1);
            return 1;
        }
        if (read_byte(bus, CONNECTION_DISCOVERED_COUNT) == 0) {
            write_byte(bus, CONNECTION_ENUMERATION_INHIBIT, 1);
            return 1;
        }
        if (bus->probe_discovery_status(bus->context) == 0) {
            bus->finish_discovery(bus->context);
        } else {
            if (read_byte(bus, CONNECTION_DISCOVERY_RETRIES) >= MAX_DISCOVERY_RETRIES) {
                write_byte(bus, CONNECTION_ACTIVITY, 0);
                write_byte(bus, CONNECTION_DISCOVERED_COUNT, 0);
                write_byte(bus, CONNECTION_ENUMERATION_INHIBIT, 1);
                return 1;
            }
            write_byte(bus, CONNECTION_DISCOVERY_RETRIES,
                       (uint8_t)(read_byte(bus, CONNECTION_DISCOVERY_RETRIES) + 1u));
            write_byte(bus, CONNECTION_RECOVERY_TICKS, 10);
            write_byte(bus, CONNECTION_POWER_CYCLE_REQUEST, 1);
            write_byte(bus, CONNECTION_DISCOVERED_COUNT, 0);
        }
    }

    if (read_byte(bus, CONNECTION_DISCOVERED_COUNT) != 0) {
        uint8_t index = 0;
        while (index < read_byte(bus, CONNECTION_DISCOVERED_COUNT)) {
            if (poll_connection(bus, index))
                return 1;
            ++index;
        }

        if (all_work_items_are_terminal(bus)) {
            write_byte(bus, CONNECTION_ACTIVITY, 0);
            return 1;
        }
    }

    uint8_t global_event = read_byte(bus, CONNECTION_GLOBAL_EVENT);
    if (global_event == GLOBAL_EVENT_REQUEST_RESTART ||
        (global_event == 0 && read_byte(bus, CONNECTION_RECOVERY_TICKS) >= POWER_REENABLE_TICK)) {
        write_byte(bus, CONNECTION_RESTART_REQUEST, 1);
        return 1;
    }
    return 0;
}
