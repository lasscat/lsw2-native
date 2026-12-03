/* Converted from lsw2-cpp (func_02021b6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02021b6c(ds_ptr obj, ds_ptr arg_va) {
    ds_ptr *arg = (arg_va != 0u) ? DS_PTR(ds_ptr, arg_va) : NULL;
    ds_ptr other = *arg;
    u16 h         = DS_FIELD_R(u16, other, 0xc);
    if (h != 1 && h != 2) {
        return;
    }
    DS_VCALL(other, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), other, obj, 10, 0);
    if (DS_FIELD_R(u16, obj, 0x212) != 0x14e) {
        return;
    }
    DS_FIELD_R(u32, obj, 0x8) |= 0x800;
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 1);
    DS_FIELD_W(u8, obj, 0x1bc, 5);
}
