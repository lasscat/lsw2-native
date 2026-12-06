#ifndef LSW2_DS_PARITY_H
#define LSW2_DS_PARITY_H

#include "ds_types.h"

/* Optional instrumentation called at the game update, pad-read, and state-factory boundaries. */
typedef void (*ds_parity_state_fn)(u32 type, s32 a2, s32 *a3, s32 a4);

void ds_parity_set_hooks(void (*update)(void), u16 (*buttons)(void));
void ds_parity_set_state_hook(ds_parity_state_fn hook);
void ds_parity_update(void);
u16 ds_parity_buttons(void);
void ds_parity_state_factory(u32 type, s32 a2, s32 *a3, s32 a4);

#endif
