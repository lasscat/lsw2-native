/* Converted from lsw2-cpp (func_02062868) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Actor {
    ds_ptr vtable;
    u8 field04[52];} Actor;

void func_02062868(ds_ptr entries, s32 arg, s32 index) {
    int i = 0;
    if (index >= 2) {
        i = 1;
    }
    // ldr r2, [r0, r2]! loads the vtable at [entries + i*0x38] and leaves
    // r0 = &entries[i], which becomes the `this` argument of the slot-0xc call.
    ds_ptr obj = (ds_ptr)((u32)entries + (u32)i * 0x38u);
    DS_VCALL(obj, 0xcu, void (*)(ds_ptr, s32), obj, arg);
}
