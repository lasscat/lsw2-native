/* Converted from lsw2-cpp (func_0206113c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Matched C helpers (keeps the plain ROM entry names).

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.

void func_0206113c(ds_ptr obj, s32 flags) {
    if ((flags & 1) == 0) {
        return;
    }
    ds_ptr node = DS_FIELD_R(ds_ptr, obj, 0x4);
    while (node != 0) {
        s32 item = DS_FIELD_R(s32, node, 0x0);
        node     = DS_FIELD_R(ds_ptr, node, 0x4);
        if (item != 0) {
            func_02062048(item);
            func_0205e84c(item);
        }
    }
    DS_VCALL(obj, 0x18u, void (*)(ds_ptr), obj);
}
