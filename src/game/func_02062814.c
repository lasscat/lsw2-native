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

void func_02062814(ds_ptr entries, s32 arg, s32 selector, s32 index) {
    int i = 0;
    if (index >= 2) {
        i = 1;
    }
    switch (selector) {
        case 0:
            entries[i].unknown08(arg);
            break;
        case 1:
            entries[i].unknown10(arg);
            break;
    }
}
