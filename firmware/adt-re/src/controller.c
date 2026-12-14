#include "controller.h"
#include "platform.h"

/* Bank-zero CPU CE2F..CE85, called by the unresolved CDD7 early setup.
 * Each helper's DPTR changes are resolved here into the actual XDATA address.
 * Keep repeated volatile reads and writes, including BCAB's CC38 tail.
 * These names record locations; physical register roles remain unresolved.
 */
#define SETUP_CC30 0xcc30u
#define SETUP_E710 0xe710u
#define SETUP_C6A8 0xc6a8u
#define SETUP_E324 0xe324u
#define SETUP_CC3B 0xcc3bu
#define SETUP_E717 0xe717u
#define SETUP_CC3E 0xcc3eu
#define SETUP_E716 0xe716u
#define SETUP_CC39 0xcc39u
#define SETUP_CC3A 0xcc3au
#define SETUP_CC38 0xcc38u
#define SETUP_CA06 0xca06u
#define SETUP_CA81 0xca81u
#define SETUP_E7E3 0xe7e3u

void controller_apply_early_register_setup(void)
{
    register_write(SETUP_CC30, register_read(SETUP_CC30) | 1u);
    /* BCE5 selects E710 before the caller's following write. */
    register_write(SETUP_E710, (register_read(SETUP_E710) & 0xe0u) | 4u);
    register_write(SETUP_C6A8, register_read(SETUP_C6A8) | 1u);
    register_write(REG_BOARD_TIMER_CONTROL, 4u);
    register_write(SETUP_E324, register_read(SETUP_E324) & 0xfbu);
    register_write(SETUP_CC3B, register_read(SETUP_CC3B) & 0xfeu);
    register_write(SETUP_E717, register_read(SETUP_E717) | 1u);
    register_write(SETUP_CC3E, register_read(SETUP_CC3E) & 0xfdu);
    register_write(SETUP_CC3B, register_read(SETUP_CC3B) & 0xfdu);
    register_write(SETUP_CC3B, register_read(SETUP_CC3B) & 0xbfu);
    /* BCEC selects E716; BCD5/BCDD left different preceding DPTR values. */
    register_write(SETUP_E716, (register_read(SETUP_E716) & 0xfcu) | 3u);
    register_write(SETUP_CC3E, register_read(SETUP_CC3E) & 0xfeu);
    register_write(SETUP_CC39, register_read(SETUP_CC39) | 2u);
    register_write(SETUP_CC3A, register_read(SETUP_CC3A) & 0xfdu);
    /* BCAB falls through BCAF and also changes CC38 before returning. */
    register_write(SETUP_CC38, register_read(SETUP_CC38) & 0xfdu);
    register_write(SETUP_CA06, (register_read(SETUP_CA06) & 0x1fu) | 0x60u);
    register_write(SETUP_CA81, register_read(SETUP_CA81) | 1u);
}

void controller_apply_mode_register(uint8_t mode)
{
    /* DCED reads this XDATA byte before it examines the argument. The bus
     * binding handles page-zero RAM and MMIO through the same access path.
     */
    uint8_t flags = register_read(RAM_CONNECTION_POLICY_FLAGS);
    if ((flags & 0x20u) == 0 || mode == 0u || mode == 2u) {
        register_write(SETUP_E7E3, 0u);
        return;
    }

    switch (mode) {
    case 4u:
        register_write(SETUP_E7E3, 0x30u);
        break;
    case 1u:
        register_write(SETUP_E7E3, 0xccu);
        break;
    case 0xffu:
        register_write(SETUP_E7E3, 0xfcu);
        break;
    default:
        /* All other arguments return without reading or writing E7E3. */
        break;
    }
}
