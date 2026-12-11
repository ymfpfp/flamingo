#include "firmware.h"

/* GPIO register effects are recovered directly. The physical pin assignments
 * remain uncertain, so the two controlled outputs use neutral numbers.
 * Source functions: 5196, E02E, E725, E4FB (bank zero), DD5F (bank one).
 */

void gpio_initialize(void)
{
    register_write(REG_GPIO_CONTROL0,
                   (register_read(REG_GPIO_CONTROL0) & 0xf7u) | 8u);
    register_write(REG_GPIO_OUTPUT0, register_read(REG_GPIO_OUTPUT0) & 0xdfu);
    register_write(REG_GPIO_CONTROL0,
                   (register_read(REG_GPIO_CONTROL0) & 0xdfu) | 0x20u);
    register_write(REG_GPIO_MODE0,
                   (register_read(REG_GPIO_MODE0) & 0xe0u) | 7u);
    register_write(REG_GPIO_OUTPUT1, register_read(REG_GPIO_OUTPUT1) & 0xfbu);
    register_write(REG_GPIO_CONTROL1,
                   (register_read(REG_GPIO_CONTROL1) & 0xfbu) | 4u);
    register_write(REG_GPIO_MODE1, register_read(REG_GPIO_MODE1) & 0xe0u);
}

void gpio_enable_outputs(void)
{
    if ((register_read(REG_GPIO_OUTPUT0) & 0x20u) == 0) {
        RAM8(RAM_CONNECTION_DIRTY) = 1;
        register_write(REG_GPIO_OUTPUT0,
                       (register_read(REG_GPIO_OUTPUT0) & 0xdfu) | 0x20u);
        register_write(REG_GPIO_CONTROL0,
                       (register_read(REG_GPIO_CONTROL0) & 0xdfu) | 0x20u);
    }
    if ((register_read(REG_GPIO_OUTPUT1) & 4u) == 0) {
        register_write(REG_GPIO_OUTPUT1,
                       (register_read(REG_GPIO_OUTPUT1) & 0xfbu) | 4u);
        register_write(REG_GPIO_CONTROL1,
                       (register_read(REG_GPIO_CONTROL1) & 0xfbu) | 4u);
    }
}

void gpio_start_connection(void)
{
    RAM8(RAM_CONNECTION_COUNTER_HIGH) = 0;
    RAM8(RAM_CONNECTION_COUNTER_LOW) = 0;
    RAM8(RAM_CONNECTION_POLL_HOLD) = 0;
    gpio_enable_outputs();
    firmware_service_run(SERVICE_CONNECTION_CLEANUP);
}

void gpio_disable_outputs(void)
{
    register_write(REG_GPIO_OUTPUT0, register_read(REG_GPIO_OUTPUT0) & 0xdfu);
    register_write(REG_GPIO_OUTPUT1, register_read(REG_GPIO_OUTPUT1) & 0xfbu);
    firmware_service_run_u8(SERVICE_OUTPUT_SETTLE_DELAY, 15);
    RAM8(RAM_CONNECTION_DIRTY) = 1;
    firmware_service_run(SERVICE_CONNECTION_CLEANUP);
}

void gpio_apply_command(uint8_t mode, uint8_t argument)
{
    RAM8(RAM_COMMAND_ARGUMENT0) = mode;
    RAM8(RAM_COMMAND_ARGUMENT1) = argument;
    if (firmware_service_result(SERVICE_GPIO_COMMAND_ALLOWED) != 0) {
        if (RAM8(RAM_COMMAND_ARGUMENT0) == 1)
            firmware_service_run_u8(SERVICE_GPIO_COMMAND_ENABLE,
                                    RAM8(RAM_COMMAND_ARGUMENT1));
        else
            firmware_service_run_u8(SERVICE_GPIO_COMMAND_DISABLE,
                                    RAM8(RAM_COMMAND_ARGUMENT1));

        if (RAM8(RAM_COMMAND_ARGUMENT0) == 1)
            register_write(REG_GPIO_OUTPUT1,
                           (register_read(REG_GPIO_OUTPUT1) & 0xfbu) | 4u);

        /* Preserve non-boolean inputs: three argument bits affect output
         * bits 5..7, while only existing bit 5 is cleared first. */
        uint8_t output_bits = (RAM8(RAM_COMMAND_ARGUMENT0) & 7u) << 5;
        register_write(REG_GPIO_OUTPUT0,
                       (register_read(REG_GPIO_OUTPUT0) & 0xdfu) | output_bits);
    }
    firmware_service_run(SERVICE_GPIO_COMMAND_FOLLOWUP);
    /* Original messages at these CODE addresses: "PwrOn]" and "Pwroff]". */
    firmware_log_code_string(RAM8(RAM_COMMAND_ARGUMENT0) == 1 ? 0x3b05 : 0x3b0c);
}
