/* Standalone Flamingo slot-power diagnostic, using the proven v2 UART path.
 * Selected PDX instructions: startup 519F..51B7; enable E02E..E046.
 * This image does not run the USB/PCIe stack or the vendor connection loop.
 * Register readback does not measure the HDDPC pin or either slot voltage.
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

#define PRESENCE_INPUT   MMIO8(0xc650)
#define POWER_OUTPUT     MMIO8(0xc656)
#define POWER_CONTROL    MMIO8(0xc65b)
#define POWER_MODE       MMIO8(0xc62d)

struct pin_snapshot {
    uint8_t input;
    uint8_t output;
    uint8_t control;
    uint8_t mode;
};

/* The startup hook skips RAM initialization. Capture every field before use. */
static __data struct pin_snapshot boot_state;
static __data struct pin_snapshot off_state;
static __data struct pin_snapshot on_state;
static __data struct pin_snapshot held_state;

/* Keep startup and UART behavior identical to the working main.c v2 test. */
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
    UART_CONTROL |= 0x02;
    UART_LINE &= 0xf7;
    UART_SETUP |= 0x01;
}

static void uart_putc(uint8_t value)
{
    volatile uint16_t delay;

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

    for (outer = 0; outer != 32; ++outer) {
        for (inner = 0; inner != 0xffff; ++inner) {
            __asm
                nop
            __endasm;
        }
    }
}

static void capture_snapshot(struct pin_snapshot __data *state)
{
    state->input = PRESENCE_INPUT;
    state->output = POWER_OUTPUT;
    state->control = POWER_CONTROL;
    state->mode = POWER_MODE;
}

static void print_snapshot(const __code char *label,
                           const struct pin_snapshot __data *state)
{
    uart_puts(label);
    uart_puts(" C650=");
    uart_puthex(state->input);
    uart_puts(" PRESENT_N=");
    uart_puts((state->input & 0x04) ? "HIGH" : "LOW");
    uart_puts(" C656=");
    uart_puthex(state->output);
    uart_puts(" C656.5=");
    uart_putc((state->output & 0x20) ? '1' : '0');
    uart_puts(" C65B=");
    uart_puthex(state->control);
    uart_puts(" C62D=");
    uart_puthex(state->mode);
    uart_puts("\r\n");
}

static void power_initialize_off(void)
{
    /* Exact selected effects at 519F..51B7. The E0 mask clears bits 0..4.
     * Omit the separate C65B.3 and C657/C65C/C632 output operations.
     */
    POWER_OUTPUT &= 0xdf;
    POWER_CONTROL |= 0x20;
    POWER_MODE = (POWER_MODE & 0xe0) | 0x07;
}

static void power_enable_once(void)
{
    /* E02E's first branch, without the vendor-only 09A4 software flag.
     * No cleanup wrapper, second output, or physical-presence gate is used.
     */
    POWER_OUTPUT |= 0x20;
    POWER_CONTROL |= 0x20;
}

void main(void)
{
    uart_initialize();
    uart_putc('U');
    uart_puts("\r\nFLAMINGO SDCC POWER PROBE v1\r\n");
    capture_snapshot(&boot_state);
    print_snapshot("BOOT", &boot_state);
    power_initialize_off();
    capture_snapshot(&off_state);
    print_snapshot("OFF", &off_state);
    uart_puts("Requesting HDDPC ON once.\r\n");
    power_enable_once();
    capture_snapshot(&on_state);

    for (;;) {
        uart_puts("\r\nFLAMINGO SDCC POWER PROBE v1\r\n");
        uart_puts("Saved BOOT/OFF/ON; live HELD:\r\n");
        /* Replay cached transitions so a receiver opened after boot sees them.
         * Only HELD is a fresh read. There are no power writes in this loop.
         */
        print_snapshot("BOOT", &boot_state);
        print_snapshot("OFF", &off_state);
        print_snapshot("ON", &on_state);
        capture_snapshot(&held_state);
        print_snapshot("HELD", &held_state);
        uart_puts("UART C006=");
        uart_puthex(UART_FREE);
        uart_puts(" C00E=");
        uart_puthex(UART_STATUS);
        uart_puts(" C007=");
        uart_puthex(UART_LINE);
        uart_puts(" CA2E=");
        uart_puthex(UART_SETUP);
        uart_puts("\r\nPower request held ON; register values are not voltages.\r\n");
        pause_between_messages();
    }
}
