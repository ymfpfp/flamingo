#include "pdx.h"

/* Complete bank-0 routine, body [0x5196, 0x51d0).
 * C656.5 is a candidate HDDPC output from a public PD register map. The
 * instruction effects are proven for this PDX binary; the pin mapping is an
 * inference and does not establish which path ran on a physical board.
 */
void pdx_gpio_initialize_5196(void)
{
    PDX_XDATA(0xc65b) = (PDX_XDATA(0xc65b) & 0xf7u) | 0x08u;
    PDX_XDATA(0xc656) &= 0xdfu;
    PDX_XDATA(0xc65b) = (PDX_XDATA(0xc65b) & 0xdfu) | 0x20u;
    PDX_XDATA(0xc62d) = (PDX_XDATA(0xc62d) & 0xe0u) | 0x07u;
    PDX_XDATA(0xc657) &= 0xfbu;
    PDX_XDATA(0xc65c) = (PDX_XDATA(0xc65c) & 0xfbu) | 0x04u;
    PDX_XDATA(0xc632) &= 0xe0u;
}

/* Complete bank-0 routines, body [0xbcb7, 0xbcbe), [0xbcbe, 0xbcc5). */
void pdx_set_bit5_bcb7(uint16_t xdata_address)
{
    PDX_XDATA(xdata_address) =
        (PDX_XDATA(xdata_address) & 0xdfu) | 0x20u;
}

void pdx_set_bit2_bcbe(uint16_t xdata_address)
{
    PDX_XDATA(xdata_address) =
        (PDX_XDATA(xdata_address) & 0xfbu) | 0x04u;
}

/* Complete bank-0 routine, body [0xe02e, 0xe058).
 * The paired register is updated only when the first register's bit is clear.
 */
void pdx_gpio_enable_e02e(void)
{
    if ((PDX_XDATA(0xc656) & 0x20u) == 0) {
        PDX_XDATA(0x09a4) = 1;
        pdx_set_bit5_bcb7(0xc656);
        pdx_set_bit5_bcb7(0xc65b);
    }
    if ((PDX_XDATA(0xc657) & 0x04u) == 0) {
        pdx_set_bit2_bcbe(0xc657);
        pdx_set_bit2_bcbe(0xc65c);
    }
}

/* Complete wrapper, body [0xe725, 0xe736); final LJMP is a tail call. */
void pdx_enable_e725(void)
{
    PDX_XDATA(0x0866) = 0;
    PDX_XDATA(0x0867) = 0;
    PDX_XDATA(0x0b80) = 0;
    pdx_gpio_enable_e02e();
    pdx_unknown_bank0_c76f();
}

/* Complete wrapper, body [0xe4fb, 0xe515); unknown cleanup is retained. */
void pdx_disable_e4fb(void)
{
    PDX_XDATA(0xc656) &= 0xdfu;
    PDX_XDATA(0xc657) &= 0xfbu;
    pdx_unknown_bank0_e4c7(0x0f);
    PDX_XDATA(0x09a4) = 1;
    pdx_unknown_bank0_c76f();
}

/* Main-loop fragment, body [0x2032, 0x206d).
 * The enum reports the next CPU address; it is not an original return value.
 * Interrupts remain disabled on exit from this fragment.
 */
enum pdx_main_enable_exit pdx_main_enable_window_2032(void)
{
    pdx_ea = false;
    if (PDX_XDATA(0x0b27) == 0)
        return PDX_MAIN_CONTINUE_20C5;

    if (PDX_XDATA(0x0a89) == 0) {
        if (PDX_XDATA(0x0b2d) != 0 || PDX_XDATA(0x0a2a) != 4) {
            PDX_XDATA(0x0a89) = 2;
        } else {
            PDX_XDATA(0x0a89) = 1;
            PDX_XDATA(0x0b8a) = 0;
            PDX_XDATA(0x0002) = 0xff;
            /* 0x04da is a bank-0 trampoline to 0xe725. */
            pdx_enable_e725();
        }
    }
    return PDX_MAIN_CONTINUE_206D;
}

/* Recovery fragment, body [0x8fff, 0x9039).
 * Counter units and the complete enclosing state machine are unknown.
 * 0x15 and 0x17 are hexadecimal counter constants, not measured durations.
 */
enum pdx_recovery_exit pdx_recovery_window_8fff(void)
{
    ++PDX_XDATA(0x0b8a); /* 8-bit wrap, as with INC A. */
    if (PDX_XDATA(0x0b8c) != 0) {
        PDX_XDATA(0x0b8c) = 0;
        PDX_XDATA(0x0b8b) = 1;
        pdx_disable_e4fb();
    }
    if (PDX_XDATA(0x0b8b) != 0) {
        if (PDX_XDATA(0x0b8a) == 0x15) {
            pdx_enable_e725();
            return PDX_RECOVERY_RETURN_ZERO;
        }
        /* SETB C; SUBB A,#0x17 compares A against 0x18. */
        if (PDX_XDATA(0x0b8a) >= 0x18)
            PDX_XDATA(0x0b8b) = 0;
        else
            return PDX_RECOVERY_RETURN_ZERO;
    }
    return PDX_RECOVERY_CONTINUE_9039;
}

/* Complete bank-1 routine, CPU [0xdd5f, 0xddc2),
 * body [0x15cca, 0x15d2d). XDATA 0x0ad1/0x0ad2 are argument scratch here.
 * Register meanings and the opaque callees are not established.
 */
void pdx_argument_control_dd5f(uint8_t r7_argument, uint8_t r5_argument)
{
    PDX_XDATA(0x0ad1) = r7_argument;
    PDX_XDATA(0x0ad2) = r5_argument;

    if (pdx_unknown_bank1_d381_result_a() != 0) {
        if (PDX_XDATA(0x0ad1) == 1)
            pdx_unknown_bank0_046c(PDX_XDATA(0x0ad2));
        else
            pdx_unknown_bank0_0467(PDX_XDATA(0x0ad2));

        if (PDX_XDATA(0x0ad1) == 1)
            PDX_XDATA(0xc657) = (PDX_XDATA(0xc657) & 0xfbu) | 0x04u;

        /* SWAP A; RLC A; ANL A,#0xe0. For arbitrary arguments,
         * bits 0..2 are ORed into bits 5..7, but only old bit 5 is cleared.
         * Simplifying this to a boolean assignment would lose behavior.
         */
        uint8_t argument_bits = (uint8_t)((PDX_XDATA(0x0ad1) & 7u) << 5);
        PDX_XDATA(0xc656) =
            (PDX_XDATA(0xc656) & 0xdfu) | argument_bits;
    }
    pdx_unknown_bank1_eee7();
    /* R3=0xff denotes a code-space generic pointer at the observed call. */
    pdx_unknown_bank0_54e9(PDX_XDATA(0x0ad1) == 1 ? 0x3b05 : 0x3b0c);
}
