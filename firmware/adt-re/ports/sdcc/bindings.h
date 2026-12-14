#ifndef PDX_SDCC_BINDINGS_H
#define PDX_SDCC_BINDINGS_H

#if !defined(__SDCC_mcs51)
#error "PDX_TARGET_SDCC requires SDCC's mcs51 target."
#endif

#include <stdint.h>

/* These aliases address the chip's memory. They allocate no backing arrays.
 * Ordinary MMIO and RAM accesses require the normal SFR93 page value zero.
 * Paged memory instructions still require a separate, reviewed adapter.
 */
#define firmware_xdata ((volatile __xdata uint8_t *)0x0000)
#define firmware_idata ((volatile __idata uint8_t *)0x00)

/* IE/IP bit addresses observed in the original startup and application.
 * These bindings do not provide vectors, handlers, or interrupt-safe frames.
 * An executable target must keep IE disabled until those pieces exist.
 */
__sbit __at(0xaf) interrupts_enabled;
__sbit __at(0xa8) external_interrupt0_enabled;
__sbit __at(0xaa) external_interrupt1_enabled;
__sbit __at(0xb8) external_interrupt0_high_priority;
__sbit __at(0xba) external_interrupt1_high_priority;

#endif
