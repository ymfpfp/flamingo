#include "pdx.h"

/* Predicate from bank-0 body [0x92da, 0x9303). The containing routine reads
 * candidates through 0xe888 and retries up to six times. Those input-loading
 * and field-parsing paths are outside this fragment.
 */
bool pdx_config_checksum_window_92da(void)
{
    if (PDX_XDATA(0x707e) != 0x5a)
        return false;

    uint8_t sum = 0;
    for (uint16_t address = 0x7004; address < 0x707f; ++address)
        sum = (uint8_t)(sum + PDX_XDATA(address));

    return sum == PDX_XDATA(0x707f);
}

/* Field extraction, bank-0 body [0x9436, 0x9444). The shared exit below
 * overwrites this value even after a successful parse.
 */
void pdx_config_bit7_window_9436(void)
{
    PDX_XDATA(0x0b2d) = (PDX_XDATA(0x707d) >> 7) & 1u;
}

/* Shared-exit fragment, bank-0 body [0x948d, 0x949a).
 * Valid parsing and exhausted candidate retries both reach this fragment.
 * It does not establish a special behavior for an erased configuration.
 */
void pdx_config_shared_exit_window_948d(void)
{
    PDX_XDATA(0x0b30) |= 1u;
    PDX_XDATA(0x0b2d) = 1;
}
