#include "firmware.h"
#include "board.h"

/* Application entry and complete polling loop: bank-zero CPU 0x1fe7..0x2222.
 * The original function never returns. The initialize/poll split preserves
 * its order and exposes one complete iteration for host-side comparisons.
 * See main_evidence.json for source bytes and services.json for unresolved
 * callees. No address-named decompiler variables are used in this module.
 */

static void mark_link_work_pending(void)
{
    RAM8(RAM_LINK_WORK_PENDING) = 1;
    RAM8(RAM_LINK_WORK_FLAGS) = 1;
}

static uint8_t link_state(void)
{
    return register_read(REG_LINK_STATE) >> 4;
}

static bool controller_events_pending(void)
{
    /* CPU 0x5242: keep the two reads in their original order. */
    uint8_t secondary = register_read(REG_CONTROLLER_SECONDARY_STATUS);
    uint8_t primary = register_read(REG_CONTROLLER_EVENTS);
    return (primary & 1u) != 0 || (secondary & 0x40u) != 0;
}

static void start_enable_timer(void)
{
    register_write(REG_ENABLE_TIMER_CONTROL, 4);
    register_write(REG_ENABLE_TIMER_CONTROL, 1);
}

static uint8_t consume_enable_timer(void)
{
    /* Complete wrapper at CPU 0x2223. Its R7 result becomes A. */
    register_write(REG_ENABLE_TIMER_CONTROL, 4);
    register_write(REG_ENABLE_TIMER_CONTROL, 2);
    return connection_poll_recovery(&firmware_connection_bus);
}

static void stop_recovery_timers(void)
{
    /* Complete routine at bank-zero CPU 0xe5a7. */
    RAM8(RAM_RECOVERY_INPUT_CHANGED) = 0;
    register_write(REG_RECOVERY_TIMER_CONTROL, 4);
    register_write(REG_RECOVERY_TIMER_CONTROL, 2);
    register_write(REG_ENABLE_TIMER_CONTROL, 4);
    register_write(REG_ENABLE_TIMER_CONTROL, 2);
}

void firmware_initialize(void)
{
    RAM8(RAM_ENABLE_PHASE) = ENABLE_NOT_EVALUATED;
    register_write(REG_SYSTEM_ENABLE, register_read(REG_SYSTEM_ENABLE) | 1u);
    firmware_service_run(SERVICE_EARLY_CONTROLLER_SETUP);
    gpio_initialize();
    /* CPU 0xe8a2 is an empty RET hook. */
    board_initialize();

    if ((register_read(REG_BOOT_STATUS) & 2u) != 0) {
        mark_link_work_pending();
        /* 0x5260 leaves DPTR at RAM_LINK_WORK_KIND. The following write
         * therefore targets that RAM byte, not REG_BOOT_STATUS. */
        RAM8(RAM_LINK_WORK_KIND) = 5;
        gpio_disable_outputs();
    }

    firmware_service_run(SERVICE_INITIAL_CONNECTION_SETUP);
    uint8_t modes = RAM8(RAM_RUNTIME_MODE_FLAGS);
    if ((modes & 0x83u) != 0) {
        if ((modes & 0x81u) != 0)
            firmware_service_run(SERVICE_OPTIONAL_MODE_SETUP);
        firmware_service_run(SERVICE_OPTIONAL_AUXILIARY_SETUP);
        firmware_service_run(SERVICE_OPTIONAL_PRIMARY_SETUP);
        firmware_service_run(SERVICE_OPTIONAL_FINAL_SETUP);
    }

    external_interrupt0_high_priority = false;
    external_interrupt1_high_priority = false;
    external_interrupt0_enabled = true;
    external_interrupt1_enabled = true;
    interrupts_enabled = true;
}

static void poll_enable_sequence(void)
{
    if (RAM8(RAM_ENABLE_SEQUENCE_REQUESTED) == 0)
        return;

    if (RAM8(RAM_ENABLE_PHASE) == ENABLE_NOT_EVALUATED) {
        if (RAM8(RAM_CONFIGURATION_ENABLE_OVERRIDE) != 0 ||
            RAM8(RAM_CONFIGURATION_MODE) != 4) {
            RAM8(RAM_ENABLE_PHASE) = ENABLE_EVENT_CHECK;
        } else {
            RAM8(RAM_ENABLE_PHASE) = ENABLE_WAITING_FOR_TIMER;
            RAM8(RAM_RECOVERY_TICKS) = 0;
            RAM8(RAM_ENABLE_COMMAND_RESULT) = 0xff;
            gpio_start_connection();
        }
    }

    if (RAM8(RAM_ENABLE_PHASE) == ENABLE_WAITING_FOR_TIMER &&
        (register_read(REG_ENABLE_TIMER_CONTROL) & 1u) == 0) {
        if ((register_read(REG_ENABLE_TIMER_CONTROL) & 2u) == 0) {
            start_enable_timer();
        } else if (consume_enable_timer() != 0) {
            RAM8(RAM_ENABLE_PHASE) = ENABLE_EVENT_CHECK;
            RAM8(RAM_CONNECTION_DIRTY) = 1;
            firmware_service_run(SERVICE_CONNECTION_CLEANUP);
        }
    }

    if (RAM8(RAM_ENABLE_PHASE) == ENABLE_EVENT_CHECK &&
        (register_read(REG_LINK_CONTROL) & 0x40u) != 0 &&
        (register_read(REG_LINK_EVENT) & 2u) != 0) {
        mark_link_work_pending();
        /* The same DPTR side effect as in firmware_initialize applies. */
        RAM8(RAM_LINK_WORK_KIND) = 5;
        firmware_service_run(SERVICE_LINK_EVENT);
    }
}

static void poll_auxiliary_work(void)
{
    if ((RAM8(RAM_RUNTIME_MODE_FLAGS) & 0x83u) != 0 &&
        RAM8(RAM_AUXILIARY_WORK_PENDING) != 0) {
        interrupts_enabled = false;
        firmware_service_run(SERVICE_AUXILIARY_POLL);
        if (RAM8(RAM_AUXILIARY_FOLLOWUP_PENDING) != 0)
            firmware_service_run(SERVICE_AUXILIARY_FOLLOWUP);
        interrupts_enabled = true;
    }

    if (RAM8(RAM_HOST_TRANSFER_PENDING) != 0) {
        interrupts_enabled = false;
        firmware_service_run(SERVICE_HOST_TRANSFER);
        interrupts_enabled = true;
    }
}

static void wait_for_link_transition(void)
{
    if (link_state() == 10) {
        interrupts_enabled = false;
        while (link_state() == 10) {
            /* The original waits without a software timeout. */
        }
        interrupts_enabled = true;
    } else if (link_state() == 11) {
        interrupts_enabled = false;
        register_write(REG_LINK_CONTROL,
                       register_read(REG_LINK_CONTROL) | 0x40u);
        register_write(REG_LINK_COMMAND, 0x10);
        while (link_state() == 11) {
        }
        interrupts_enabled = true;
    }
}

static void poll_periodic_timer(void)
{
    if (RAM8(RAM_PERIODIC_TIMER_ENABLED) == 0 ||
        (register_read(REG_PERIODIC_TIMER_CONTROL) & 2u) == 0)
        return;

    interrupts_enabled = false;
    register_write(REG_PERIODIC_TIMER_CONTROL, 2);

    if (!controller_events_pending()) {
        uint8_t event_flags = RAM8(RAM_CONNECTION_EVENT_FLAGS);
        if (event_flags != 0 &&
            (register_read(REG_CONNECTION_EVENT) & 1u) != 0) {
            if ((event_flags & 2u) != 0 &&
                (RAM8(RAM_CONNECTION_POLICY_FLAGS) & 8u) != 0) {
                RAM8(RAM_DEFERRED_SERVICE_PENDING) = 1;
                firmware_service_run_u8(SERVICE_DEFERRED_CONNECTION_EVENT, 1);
            }
            register_write(REG_CONNECTION_EVENT,
                           register_read(REG_CONNECTION_EVENT) & 0xfeu);
            RAM8(RAM_PERIODIC_EVENT_PENDING) = 0;
        }
    }

    if (!controller_events_pending() && RAM8(RAM_RESUME_INHIBITED) == 0)
        register_write(REG_LINK_RESUME, register_read(REG_LINK_RESUME) | 1u);
    interrupts_enabled = true;
}

static void poll_recovery_event(void)
{
    /* The producer and time unit of IDATA 0x6a remain unconfirmed. */
    if (firmware_idata[0x6a] != 11)
        return;

    interrupts_enabled = false;
    RAM8(RAM_DISPATCH_PERIODIC_EVENT) = 0;

    if (RAM8(RAM_PERIODIC_EVENT_PENDING) != 0) {
        RAM8(RAM_DISPATCH_PERIODIC_EVENT) = 1;
    } else if ((register_read(REG_RECOVERY_TIMER_CONTROL) & 1u) != 0) {
        if ((register_read(REG_ENABLE_TIMER_CONTROL) & 1u) == 0) {
            if ((register_read(REG_ENABLE_TIMER_CONTROL) & 2u) == 0)
                start_enable_timer();
            else if (consume_enable_timer() != 0)
                RAM8(RAM_DISPATCH_PERIODIC_EVENT) = 1;
        }
    } else if ((register_read(REG_RECOVERY_TIMER_CONTROL) & 2u) != 0) {
        if (RAM8(RAM_RECOVERY_INPUT_PRESENT) == 0)
            RAM8(RAM_RECOVERY_INPUT_CHANGED) = 1;
        (void)connection_poll_recovery(&firmware_connection_bus);
        RAM8(RAM_DISPATCH_PERIODIC_EVENT) = 1;
    } else {
        stop_recovery_timers();
        register_write(REG_RECOVERY_TIMER_CONTROL, 1);
        RAM8(RAM_RECOVERY_TICKS) = 0;
    }

    if (RAM8(RAM_DISPATCH_PERIODIC_EVENT) != 0) {
        firmware_idata[0x6a] = 0;
        if ((register_read(REG_CONTROLLER_MODE) & 1u) == 0)
            firmware_service_run(SERVICE_CONTROLLER_MODE0_EVENT);
        else
            firmware_service_run_u8(SERVICE_CONTROLLER_MODE1_EVENT, 0);
        stop_recovery_timers();
    }
    interrupts_enabled = true;
}

void firmware_poll_once(void)
{
    interrupts_enabled = false;
    poll_enable_sequence();
    interrupts_enabled = true;

    firmware_service_run(SERVICE_LINK_POLL);
    poll_auxiliary_work();
    wait_for_link_transition();

    interrupts_enabled = false;
    firmware_service_run(SERVICE_CONTROLLER_EVENTS);
    interrupts_enabled = true;

    poll_periodic_timer();
    if (RAM8(RAM_CONNECTION_SERVICE_STATE) != 15) {
        interrupts_enabled = false;
        firmware_service_run(SERVICE_CONNECTION_STATE);
        interrupts_enabled = true;
    }
    poll_recovery_event();
}

void firmware_main(void)
{
    firmware_initialize();
    for (;;)
        firmware_poll_once();
}
