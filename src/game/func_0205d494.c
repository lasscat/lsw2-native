/* Converted from lsw2-cpp (func_0205d494) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// The vtable of this class lives in the ROM data; only its address point is
// referenced here (data_020fe614 = slot 0x00 = func_0205d39c).
// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity5D to DS_VCALL */

void func_0205d494(ds_ptr obj, s32 key) {
    ds_ptr node = func_0205d6a0(obj, key);
    if (node == 0) {
        return;
    }
    DS_VCALL(obj, 0x28u, void (*)(ds_ptr, ds_ptr), obj, node);
    DS_FIELD_R(u16, obj, 0xc) -= 1;
}
