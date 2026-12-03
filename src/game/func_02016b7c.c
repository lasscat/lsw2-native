/* Converted from lsw2-cpp (func_02016b7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02016b7c(ds_ptr obj) {
    if (DS_FIELD_R(u16, obj, 0x212) != 0x11c) {
        return;
    }
    DS_FIELD_W(u8, obj, 0x214, 0xa);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x44, 0, 1, 1);
}
