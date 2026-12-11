#ifndef PDX_CONNECTION_H
#define PDX_CONNECTION_H

#include <stdbool.h>
#include <stdint.h>

/* Names describe the observed state-machine behavior. They do not claim
 * undocumented ASMedia protocol-state names or physical timer units. */
enum connection_location {
    CONNECTION_GLOBAL_EVENT = 0x0002,
    CONNECTION_READY_COUNT = 0x05b5,
    CONNECTION_RESTART_REQUEST = 0x05b6,
    CONNECTION_WORK_TABLE = 0x06e9,
    CONNECTION_SELECTED_PORT = 0x0864,
    CONNECTION_PORT_MAP = 0x0866,
    CONNECTION_PORT_PHASE_TABLE = 0x0872,
    CONNECTION_DISCOVERED_COUNT = 0x09a3,
    CONNECTION_CLEANUP_REQUEST = 0x09a4,
    CONNECTION_ACTIVITY = 0x09a6,
    CONNECTION_FEATURE_ACTIONS = 0x0b36,
    CONNECTION_ENUMERATION_INHIBIT = 0x0b62,
    CONNECTION_RECOVERY_TICKS = 0x0b8a,
    CONNECTION_POWER_CYCLE_ACTIVE = 0x0b8b,
    CONNECTION_POWER_CYCLE_REQUEST = 0x0b8c,
    CONNECTION_DISCOVERY_RETRIES = 0x0b8d
};

enum connection_work_state {
    CONNECTION_WORK_PENDING = 0,
    CONNECTION_WORK_COMPLETE = 1,
    CONNECTION_WORK_STOPPED = 0x0f
};

enum connection_port_phase {
    CONNECTION_PHASE_FAILED = 1,
    CONNECTION_PHASE_PROBE = 2,
    CONNECTION_PHASE_ATTACH = 3,
    CONNECTION_PHASE_READY = 4,
    CONNECTION_PHASE_RESTART = 5,
    CONNECTION_PHASE_CHECK = 0x12,
    CONNECTION_PHASE_WAIT_RETRY = 0x13,
    CONNECTION_PHASE_RESET_ENGINE = 0x10
};

/* Callbacks preserve unresolved firmware call edges. They can modify XDATA;
 * the recovered caller rereads shared state where the original code does.
 * The current physical port is stored at CONNECTION_SELECTED_PORT before
 * per-port operations. The logical index is passed explicitly only where
 * the source actually supplies it. All callbacks are required on their paths.
 * Addresses in comments identify original targets, not public API names. */
struct connection_bus {
    void *context;
    uint8_t (*read8)(void *context, uint16_t address);
    void (*write8)(void *context, uint16_t address, uint8_t value);
    void (*set_gpio_enabled)(void *context, bool enabled); /* E725 / E4FB. */
    void (*delay_timer)(void *context, uint8_t selector, uint16_t reload); /* E736. */
    void (*reset_connection_engine)(void *context); /* A8E2. */
    void (*set_discovery_mode)(void *context, uint8_t mode); /* CD24. */
    void (*prepare_discovery)(void *context); /* C492. */
    uint8_t (*enumerate_connections)(void *context, uint8_t mode,
                                     uint8_t first_port); /* A165, R7/R5. */
    uint8_t (*probe_discovery_status)(void *context); /* C708. */
    void (*finish_discovery)(void *context); /* C567. */
    void (*cleanup_connections)(void *context); /* C76F. */
    uint8_t (*poll_probe_phase)(void *context); /* E19D, result R7. */
    uint8_t (*poll_ready_flag)(void *context); /* E5D7, result R7. */
    void (*begin_port_transition)(void *context, uint8_t enabled); /* D988. */
    void (*apply_port_transition)(void *context); /* Common 39A2. */
    uint8_t (*poll_check_phase)(void *context); /* AAA5, result R7. */
    uint8_t (*initialize_endpoint)(void *context, uint8_t logical_index); /* Bank 1 89DB. */
    void (*complete_connection_group)(void *context); /* E6A3. */
    void (*publish_connection_group)(void *context); /* Common 377A. */
};

/* Complete bank-zero routine at CPU 8FFF..927A. The result is the original
 * R7 zero/one result, not the incorrect accumulator-derived result in the raw
 * decompilation. Tick constants are invocation counts, not measured durations.
 * Register/IDATA scratch state is outside this XDATA-level interface. */
uint8_t connection_poll_recovery(struct connection_bus *bus);

#endif
