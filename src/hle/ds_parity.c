#include "ds_parity.h"

static void (*update_hook)(void);
static u16 (*buttons_hook)(void);
static ds_parity_state_fn state_hook;

void ds_parity_set_hooks(void (*update)(void), u16 (*buttons)(void)) {
    update_hook = update;
    buttons_hook = buttons;
}

void ds_parity_set_state_hook(ds_parity_state_fn hook) {
    state_hook = hook;
}

void ds_parity_update(void) {
    if (update_hook) update_hook();
}

u16 ds_parity_buttons(void) {
    return buttons_hook ? buttons_hook() : 0;
}

void ds_parity_state_factory(u32 type, s32 a2, s32 *a3, s32 a4) {
    if (state_hook) state_hook(type, a2, a3, a4);
}
