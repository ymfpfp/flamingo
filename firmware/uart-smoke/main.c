/* First standalone SDCC boot/UART test for Flamingo's ASM2464PDX.
 * UART instruction evidence and inherited-baud limits are in README.md.
 * This program does not initialize the USB or PCIe bridge.
 */
#include <stdint.h>

__sfr __at(0xa8) CPU_IE;
__sfr __at(0xd0) CPU_PSW;
__sfr __at(0x93) XDATA_PAGE;
__sfr __at(0x96) CODE_BANK;

#define MMIO8(address) (*(volatile __xdata uint8_t *)(address))
#define UART_TX       MMIO8(0xc001)
#define UART_CONTROL  MMIO8(0xc004)
#define UART_FREE     MMIO8(0xc006)
#define UART_LINE     MMIO8(0xc007)
#define UART_STATUS   MMIO8(0xc00e)
#define UART_SETUP    MMIO8(0xca2e)

/* SDCC's CRT sets SP before this hook. There are no initialized RAM globals.
 * Returning 1 skips its RAM initialization and goes directly to main.
 */
unsigned char __sdcc_external_startup(void)
{
    CPU_IE = 0;
    XDATA_PAGE = 0;
    CODE_BANK = 0;
    CPU_PSW = 0;
    return 1;
}

static void uart_initialize(void)
{
    /* Exact PDX sequence at CPU E4E1..E4FA. No baud-divisor write is known. */
    UART_CONTROL |= 0x02;
    UART_LINE &= 0xf7;
    UART_SETUP |= 0x01;
}

static void uart_putc(uint8_t value)
{
    volatile uint16_t delay;

    /* The stock 54E9 writer writes C001 directly. E6C9 is a separate drain
     * helper, not a proven prerequisite for the first transmit. Keep writes
     * independent of its status checks and pace bytes without hardware timers.
     */
    UART_TX = value;
    for (delay = 0; delay != 0xffff; ++delay) {
        __asm
            nop
        __endasm;
    }
}

static void uart_puts(const __code char *text)
{
    while (*text != '\0')
        uart_putc((uint8_t)*text++);
}

static void uart_puthex(uint8_t value)
{
    static const __code char digits[] = "0123456789ABCDEF";
    uart_putc((uint8_t)digits[value >> 4]);
    uart_putc((uint8_t)digits[value & 0x0f]);
}

static void pause_between_messages(void)
{
    uint8_t outer;
    volatile uint16_t inner;

    /* Uncalibrated pacing only; no hardware timers or interrupts. */
    for (outer = 0; outer != 32; ++outer) {
        for (inner = 0; inner != 0xffff; ++inner) {
            __asm
                nop
            __endasm;
        }
    }
}

void main(void)
{
    uart_initialize();
    for (;;) {
        /* Emit a byte before any UART status read, even if the FIFO reports 0. */
        uart_putc('U');
        uart_puts("\r\nFLAMINGO SDCC UART TEST v2\r\n");
        uart_puts("C006=");
        uart_puthex(UART_FREE);
        uart_puts(" C00E=");
        uart_puthex(UART_STATUS);
        uart_puts(" C007=");
        uart_puthex(UART_LINE);
        uart_puts(" CA2E=");
        uart_puthex(UART_SETUP);
        uart_puts("\r\n");
        pause_between_messages();
    }
}
