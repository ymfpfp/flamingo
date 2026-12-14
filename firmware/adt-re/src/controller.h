#ifndef PDX_CONTROLLER_H
#define PDX_CONTROLLER_H

#include <stdint.h>

/* Complete bank-zero CE2F routine and its directly reached bit helpers.
 * Register names identify addresses, not undocumented hardware functions.
 */
void controller_apply_early_register_setup(void);

/* Complete DCED..DD22 leaf. The mode is the original R7 input value;
 * the physical function of the selected E7E3 values remains unresolved.
 */
void controller_apply_mode_register(uint8_t mode);

#endif
