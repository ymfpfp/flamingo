#ifndef PDX_FIRMWARE_H
#define PDX_FIRMWARE_H

#include "platform.h"
#include "connection.h"

/* A port supplies this bus for the unresolved per-device operations. The
 * recovered connection state machine itself is implemented in connection.c. */
extern struct connection_bus firmware_connection_bus;

enum enable_phase {
    ENABLE_NOT_EVALUATED = 0,
    ENABLE_WAITING_FOR_TIMER = 1,
    ENABLE_EVENT_CHECK = 2
};

void firmware_initialize(void);
void firmware_poll_once(void);
void firmware_main(void);

void gpio_initialize(void);
void gpio_enable_outputs(void);
void gpio_start_connection(void);
void gpio_disable_outputs(void);
void gpio_apply_command(uint8_t mode, uint8_t argument);

#endif
