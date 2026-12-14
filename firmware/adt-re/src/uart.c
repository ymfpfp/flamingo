#include "uart.h"
#include "platform.h"

/* UART initialization: bank-zero CPU 0xe4e1..0xe4fa, called through 0x04b2.
 * The register accesses and their order match the original PDX instructions.
 * CA2E bit 0 has an unresolved hardware role. No baud-divisor setup occurs
 * here; the UART inherits its earlier clock and baud configuration.
 * Source bytes and verification scope are recorded in uart_evidence.json.
 */
void uart_initialize(void)
{
    register_write(REG_UART_FIFO_CONTROL,
                   register_read(REG_UART_FIFO_CONTROL) | 0x02u);
    register_write(REG_UART_LINE_CONTROL,
                   register_read(REG_UART_LINE_CONTROL) & 0xf7u);
    register_write(REG_UART_SETUP_CA2E,
                   register_read(REG_UART_SETUP_CA2E) | 0x01u);
}
