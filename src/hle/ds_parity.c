#include "ds_parity.h"

static void (*update_hook)(void);
static u16 (*buttons_hook)(void);

void ds_parity_set_hooks(void (*update)(void), u16 (*buttons)(void)) {
    update_hook = update;
    buttons_hook = buttons;
}

void ds_parity_update(void) {
    if (update_hook) update_hook();
}

u16 ds_parity_buttons(void) {
    return buttons_hook ? buttons_hook() : 0;
}
