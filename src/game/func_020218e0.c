/* Converted from lsw2-cpp (func_020218e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_020218e0(ds_ptr obj) {
    if (DS_FIELD_R(u8, obj, 0x1bc) != 0) {
        return;
    }
    DS_FIELD_W(u8, obj, 0x1d8, DS_FIELD_R(s8, obj, 0x1d8) + 1);
    if (DS_FIELD_R(s8, obj, 0x1d8) < DS_FIELD_R(u8, obj, 0x1dc)) {
        return;
    }
    DS_FIELD_W(u8, obj, 0x1bc, 1);
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
    u32 t = DS_FIELD_R(u16, obj, 0x212);
    if (t == 0xa9 || t == 0x8d || t == 0x141 || t == 0xfc) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 1, 1, 0);
    }
    u32 t2 = DS_FIELD_R(u16, obj, 0x212);
    if (t2 == 0x137 || t2 == 0xfa || t2 == 0xfb) {
        func_020140f8(obj);
        func_02016664(obj);
        DS_FIELD_R(u32, obj, 8) |= 2;
    }
}
