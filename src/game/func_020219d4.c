/* Converted from lsw2-cpp (func_020219d4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

u32 func_020219d4(ds_ptr obj, s32 arg) {
    if (arg == 3) {
        u16 v = DS_FIELD_R(u16, obj, 0x212);
        if (v == 0x134) {
            func_02016664(obj);
            DS_FIELD_W(u8, obj, 0x1bc, 3);
            return 3;
        }
        func_02016664(obj);
        if (DS_FIELD_R(u16, obj, 0x212) == 0xb4) {
            DS_FIELD_R(u16, obj, 0x210) |= 1;
            DS_FIELD_W(u32, obj, 0x194, 0x800);
            DS_FIELD_W(u8, obj, 0x1bc, 3);
        }
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 0);
        if (DS_FIELD_R(u16, obj, 0x212) == 0xfc) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 1, 1, 0);
        }
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
        u16 z = DS_FIELD_R(u16, obj, 0x212);
        if (z == 0xa9 || z == 0x8d || z == 0x141) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8c, 1, 1, 0);
        }
        func_0209f9d8(obj + 0xd4);
        DS_FIELD_W(u8, obj, 0x1bc, 3);
        return 3;
    } else {
        DS_FIELD_W(u8, obj, 0x1bc, 0);
        return 0;
    }
}
