/* Converted from lsw2-cpp (func_0201dabc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0201dabc(ds_ptr obj) {
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
    DS_FIELD_W(u8, obj, 0x1bc, 2);
    DS_FIELD_R(u32, obj, 0x8) |= 1;
}
