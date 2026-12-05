/* Converted from lsw2-cpp (func_02062814) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
// Same Actor62814 interface as src/auto/func_02062868.cpp (element stride 0x38).
// Slots 0x08 and 0x10 receive the second argument.
typedef struct Actor62814 {
    ds_ptr vtable;
    u8 field04[52];} Actor62814;

typedef void (*Actor62814_fn)(ds_ptr self, s32 arg);

void func_02062814(ds_ptr entries, s32 arg, s32 selector, s32 index) {
    int i = 0;
    ds_ptr entry;

    if (index >= 2) {
        i = 1;
    }
    entry = (ds_ptr)((u32)entries + (u32)i * 0x38u);
    switch (selector) {
        case 0:
            DS_VCALL(entry, 0x8, Actor62814_fn, entry, arg);
            break;
        case 1:
            DS_VCALL(entry, 0x10, Actor62814_fn, entry, arg);
            break;
    }
}
