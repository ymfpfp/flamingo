/* Offline link fixture only. It is not packaged as board firmware.
 * verify_port.py executes these bounded functions with modeled memory.
 */
#include "platform.h"

void binding_check_ram(void)
{
    RAM8(0x006a) = firmware_idata[0x6a];
    firmware_idata[0x6b] = RAM8(0x006b);
    /* Upper IDATA shares numeric addresses with SFRs but is a distinct space. */
    firmware_idata[0xe1] = firmware_idata[0xe2];
}

void binding_check_mmio(void)
{
    register_write(0xc656, firmware_idata[0x6a]);
    firmware_idata[0x6b] = register_read(0xc650);
}

void binding_interrupts_clear(void)
{
    interrupts_enabled = false;
    external_interrupt0_enabled = false;
    external_interrupt1_enabled = false;
    external_interrupt0_high_priority = false;
    external_interrupt1_high_priority = false;
}

void binding_interrupts_set(void)
{
    interrupts_enabled = true;
    external_interrupt0_enabled = true;
    external_interrupt1_enabled = true;
    external_interrupt0_high_priority = true;
    external_interrupt1_high_priority = true;
}

/* A main symbol lets SDCC link the real HAL and reviewed UART module.
 * The verifier calls only the functions above and uart_initialize().
 * No reset, interrupt handler, device stack, or board boot is tested here.
 */
void main(void)
{
    for (;;) {
    }
}
