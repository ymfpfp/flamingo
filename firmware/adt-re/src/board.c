#include "board.h"
#include "platform.h"
#include "configuration.h"
#include "flash.h"

/* Complete initialization sequence: CPU 0x4b7e..0x4be3. The configuration
 * loader and SPI/timer engines are readable modules. The remaining stage
 * callbacks retain their original order without inventing callee behavior.
 */

static uint8_t configuration_read(void *context, uint16_t address)
{
    (void)context;
    return address < 0x8000 ? RAM8(address) : register_read(address);
}

static void configuration_write(void *context, uint16_t address, uint8_t value)
{
    (void)context;
    if (address < 0x8000)
        RAM8(address) = value;
    else
        register_write(address, value);
}

static void configuration_spi(void *context, uint8_t opcode, uint8_t mode)
{
    (void)context;
    spi_execute_command(opcode, mode);
}

static void configuration_feature_zero(void *context)
{
    (void)context;
    firmware_service_run(SERVICE_CONFIGURATION_FEATURE_ZERO);
}

static void configuration_feature_two(void *context)
{
    (void)context;
    firmware_service_run(SERVICE_CONFIGURATION_FEATURE_TWO);
}

void board_initialize(void)
{
    firmware_service_run(SERVICE_BEFORE_CONFIGURATION_STAGE0);
    firmware_service_run(SERVICE_BEFORE_CONFIGURATION_STAGE1);
    firmware_service_run(SERVICE_BEFORE_CONFIGURATION_STAGE2);
    firmware_service_run(SERVICE_BEFORE_CONFIGURATION_STAGE3);

    struct configuration_bus configuration = {
        .context = 0,
        .read8 = configuration_read,
        .write8 = configuration_write,
        .execute_spi_command = configuration_spi,
        .configure_feature_zero = configuration_feature_zero,
        .configure_feature_two = configuration_feature_two
    };
    configuration_load(&configuration);

    firmware_service_run(SERVICE_AFTER_CONFIGURATION_STAGE0);
    firmware_service_run(SERVICE_AFTER_CONFIGURATION_STAGE1);
    firmware_service_run(SERVICE_AFTER_CONFIGURATION_STAGE2);
    register_write(REG_SYSTEM_ENABLE, register_read(REG_SYSTEM_ENABLE) | 1u);
    register_write(REG_BUS_FEATURE_CONTROL,
                   (register_read(REG_BUS_FEATURE_CONTROL) & 0xdfu) | 0x20u);
    register_write(REG_BOARD_TIMER_CONTROL, 4);
    register_write(REG_BOARD_STATUS, register_read(REG_BOARD_STATUS) & 0xfbu);
    register_write(REG_STARTUP_OUTPUT_MASK,
                   register_read(REG_STARTUP_OUTPUT_MASK) | 0x0fu);

    /* CPU 0xe736: argument 5, reload 0x0063. Physical duration is unknown. */
    flash_timer_start(5, 99);
    while ((register_read(REG_FLASH_TIMER_CONTROL) & 2u) == 0) {
    }
    register_write(REG_FLASH_TIMER_CONTROL, 2);

    register_write(REG_STARTUP_OUTPUT_MASK,
                   register_read(REG_STARTUP_OUTPUT_MASK) & 0xf0u);
    while ((register_read(REG_BOARD_READY) & 0x30u) == 0) {
    }
    register_write(REG_BOARD_TIMER_CONTROL, 4);
    register_write(REG_BOARD_TIMER_CONTROL, 2);
    firmware_service_run(SERVICE_BOARD_FINISH_STAGE0);
    RAM8(RAM_CONNECTION_DIRTY) = 1;
    firmware_service_run(SERVICE_BOARD_FINISH_STAGE1);
    firmware_service_run(SERVICE_BOARD_FINISH_STAGE2);
}
