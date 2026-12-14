#ifndef FIRMWARE_PLATFORM_H
#define FIRMWARE_PLATFORM_H

#include <stdbool.h>
#include <stdint.h>

/* Host analysis bindings remain the default. The SDCC port selects physical
 * address spaces and interrupt bits explicitly. Address names describe
 * observed uses, not an ASMedia register specification. */
#ifdef PDX_TARGET_SDCC
#include "../ports/sdcc/bindings.h"
#else
extern volatile uint8_t firmware_xdata[65536];
extern volatile uint8_t firmware_idata[256];
extern volatile bool interrupts_enabled;
extern volatile bool external_interrupt0_enabled;
extern volatile bool external_interrupt1_enabled;
extern volatile bool external_interrupt0_high_priority;
extern volatile bool external_interrupt1_high_priority;
#endif
#define RAM8(field) (firmware_xdata[(uint16_t)(field)])

enum firmware_ram_field {
    RAM_ENABLE_COMMAND_RESULT = 0x0002,
    RAM_RECOVERY_INPUT_PRESENT = 0x05b5,
    RAM_RECOVERY_INPUT_CHANGED = 0x05b6,
    RAM_DEFERRED_SERVICE_PENDING = 0x05d8,
    RAM_AUXILIARY_WORK_PENDING = 0x070d,
    RAM_AUXILIARY_FOLLOWUP_PENDING = 0x07db,
    RAM_CONNECTION_COUNTER_HIGH = 0x0866,
    RAM_CONNECTION_COUNTER_LOW = 0x0867,
    RAM_CONNECTION_DIRTY = 0x09a4,
    RAM_CONNECTION_EVENT_FLAGS = 0x09a9,
    RAM_RUNTIME_MODE_FLAGS = 0x0a29,
    RAM_CONFIGURATION_MODE = 0x0a2a,
    RAM_ENABLE_PHASE = 0x0a89,
    RAM_DISPATCH_PERIODIC_EVENT = 0x0a8a,
    RAM_FLASH_IMAGE_REGION = 0x0004,
    RAM_FLASH_PAYLOAD_SEGMENT = 0x0005,
    RAM_FLASH_ARGUMENT_ADDRESS = 0x0acd,
    RAM_FLASH_TRANSFER_LENGTH_HIGH = 0x0ab1,
    RAM_FLASH_TRANSFER_LENGTH_LOW = 0x0ab2,
    RAM_COMMAND_ARGUMENT0 = 0x0ad1,
    RAM_COMMAND_ARGUMENT1 = 0x0ad2,
    RAM_PROGRAM_ADDRESS = 0x0ad4,
    RAM_PROGRAM_REMAINING = 0x0ad8,
    RAM_PROGRAM_CHUNK_LIMIT = 0x0ada,
    RAM_SPI_COMMAND_ADDRESS = 0x0add,
    RAM_SPI_COMMAND_COUNT = 0x0ae1,
    RAM_HOST_TRANSFER_PENDING = 0x0ae3,
    RAM_LINK_WORK_FLAGS = 0x0b12,
    RAM_LINK_WORK_KIND = 0x0b13,
    RAM_ENABLE_SEQUENCE_REQUESTED = 0x0b27,
    RAM_RESUME_INHIBITED = 0x0b2a,
    RAM_CONFIGURATION_ENABLE_OVERRIDE = 0x0b2d,
    RAM_CONNECTION_SERVICE_STATE = 0x0b2e,
    RAM_CONNECTION_POLICY_FLAGS = 0x0b36,
    RAM_PERIODIC_EVENT_PENDING = 0x0b3d,
    RAM_LINK_WORK_PENDING = 0x0b62,
    RAM_SPI_DEFAULT_CHUNK_LIMIT = 0x0b72,
    RAM_CONNECTION_POLL_HOLD = 0x0b80,
    RAM_RECOVERY_TICKS = 0x0b8a,
    RAM_RECOVERY_CYCLE_ACTIVE = 0x0b8b,
    RAM_RECOVERY_CYCLE_REQUESTED = 0x0b8c,
    RAM_PERIODIC_TIMER_ENABLED = 0x0b92,
    RAM_CONFIGURATION_TABLE_INDEX = 0x0213,
    RAM_FLASH_RECEIVE_BUFFER = 0x7000
};

enum firmware_register {
    REG_CONTROLLER_MODE = 0x9000,
    REG_CONTROLLER_EVENTS = 0x9091,
    REG_CONTROLLER_SECONDARY_STATUS = 0x9101,
    REG_LINK_EVENT = 0x91c0,
    REG_LINK_CONTROL = 0x92c2,
    REG_LINK_RESUME = 0x92c4,
    REG_LINK_COMMAND = 0x92e1,
    REG_LINK_STATE = 0x92f7,
    REG_CONNECTION_EVENT = 0xb480,
    REG_UART_TX_DATA = 0xc001,
    REG_UART_FIFO_CONTROL = 0xc004,
    REG_UART_FIFO_FREE = 0xc006,
    REG_UART_LINE_CONTROL = 0xc007,
    REG_UART_TRANSMIT_STATUS = 0xc00e,
    REG_GPIO_MODE0 = 0xc62d,
    REG_GPIO_MODE1 = 0xc632,
    REG_GPIO_OUTPUT0 = 0xc656,
    REG_GPIO_OUTPUT1 = 0xc657,
    REG_GPIO_CONTROL0 = 0xc65b,
    REG_GPIO_CONTROL1 = 0xc65c,
    REG_BOARD_READY = 0xc6b3,
    REG_BUS_FEATURE_CONTROL = 0xc801,
    REG_SPI_RECEIVE_MODE = 0xc89f,
    REG_SPI_ADDRESS_LOW = 0xc8a1,
    REG_SPI_ADDRESS_MID = 0xc8a2,
    REG_SPI_COUNT_HIGH = 0xc8a3,
    REG_SPI_COUNT_LOW = 0xc8a4,
    REG_SPI_START_STATUS = 0xc8a9,
    REG_SPI_OPCODE = 0xc8aa,
    REG_SPI_ADDRESS_HIGH = 0xc8ab,
    REG_SPI_ADDRESS_MODE = 0xc8ac,
    REG_SPI_TRANSFER_FLAGS = 0xc8ad,
    REG_SPI_BUFFER_OFFSET_HIGH = 0xc8ae,
    REG_SPI_BUFFER_OFFSET_LOW = 0xc8af,
    REG_UART_SETUP_CA2E = 0xca2e, /* UART setup bit 0; physical role unresolved. */
    REG_FLASH_TIMER_MODE = 0xcc10,
    REG_FLASH_TIMER_CONTROL = 0xcc11,
    REG_FLASH_TIMER_RELOAD_HIGH = 0xcc12,
    REG_FLASH_TIMER_RELOAD_LOW = 0xcc13,
    REG_PERIODIC_TIMER_CONTROL = 0xcc17,
    REG_RECOVERY_TIMER_CONTROL = 0xcc1d,
    REG_SYSTEM_ENABLE = 0xcc32,
    REG_BOARD_TIMER_CONTROL = 0xcc33,
    REG_BOARD_STATUS = 0xcc34,
    REG_ENABLE_TIMER_CONTROL = 0xcc5d,
    REG_BOOT_STATUS = 0xe795,
    REG_STARTUP_OUTPUT_MASK = 0xe7fa
};

uint8_t register_read(uint16_t address);
void register_write(uint16_t address, uint8_t value);

/* These boundaries still need semantic recovery. Names describe the call's
 * observed role/location in the control flow, not a recovered callee body.
 * services.json maps every boundary back to its original bank and address.
 * The callback is a model boundary, not an added vendor firmware protocol. */
enum firmware_service {
    SERVICE_EARLY_CONTROLLER_SETUP,
    SERVICE_BOARD_INITIALIZATION,
    SERVICE_INITIAL_CONNECTION_SETUP,
    SERVICE_OPTIONAL_MODE_SETUP,
    SERVICE_OPTIONAL_AUXILIARY_SETUP,
    SERVICE_OPTIONAL_PRIMARY_SETUP,
    SERVICE_OPTIONAL_FINAL_SETUP,
    SERVICE_CONNECTION_CLEANUP,
    SERVICE_LINK_POLL,
    SERVICE_LINK_EVENT,
    SERVICE_AUXILIARY_POLL,
    SERVICE_AUXILIARY_FOLLOWUP,
    SERVICE_HOST_TRANSFER,
    SERVICE_CONTROLLER_EVENTS,
    SERVICE_DEFERRED_CONNECTION_EVENT,
    SERVICE_CONNECTION_STATE,
    SERVICE_RECOVERY_POLL,
    SERVICE_CONTROLLER_MODE0_EVENT,
    SERVICE_CONTROLLER_MODE1_EVENT,
    SERVICE_OUTPUT_SETTLE_DELAY,
    SERVICE_GPIO_COMMAND_ALLOWED,
    SERVICE_GPIO_COMMAND_DISABLE,
    SERVICE_GPIO_COMMAND_ENABLE,
    SERVICE_GPIO_COMMAND_FOLLOWUP,
    SERVICE_PREPARE_CONFIGURATION_PROGRAM,
    SERVICE_CONFIGURATION_PROGRAM_GATE,
    SERVICE_BEFORE_CONFIGURATION_STAGE0,
    /* Former service index 27 is now the implemented uart_initialize(). */
    SERVICE_BEFORE_CONFIGURATION_STAGE2 = 28,
    SERVICE_BEFORE_CONFIGURATION_STAGE3,
    SERVICE_AFTER_CONFIGURATION_STAGE0,
    SERVICE_AFTER_CONFIGURATION_STAGE1,
    SERVICE_AFTER_CONFIGURATION_STAGE2,
    SERVICE_BOARD_FINISH_STAGE0,
    SERVICE_BOARD_FINISH_STAGE1,
    SERVICE_BOARD_FINISH_STAGE2,
    SERVICE_CONFIGURATION_FEATURE_ZERO,
    SERVICE_CONFIGURATION_FEATURE_TWO
};

void firmware_service_run(enum firmware_service service);
void firmware_service_run_u8(enum firmware_service service, uint8_t argument);
uint8_t firmware_service_result(enum firmware_service service);
void firmware_log_code_string(uint16_t code_address);

#endif
