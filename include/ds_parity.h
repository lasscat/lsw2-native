#ifndef LSW2_DS_PARITY_H
#define LSW2_DS_PARITY_H

#include "ds_types.h"

/* Optional instrumentation called at the game update and pad-read boundaries. */
void ds_parity_set_hooks(void (*update)(void), u16 (*buttons)(void));
void ds_parity_update(void);
u16 ds_parity_buttons(void);

#endif
