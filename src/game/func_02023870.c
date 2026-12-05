/* Converted from lsw2-cpp (func_02023870) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// Base class constructor called before this object's vptr is installed.

// The class vtable of this entity type; it stays in the ROM data.

ds_ptr func_02023870(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(u32, obj, 0x0, DS_ADDR(data_020fd878));
    DS_FIELD_W(u32, obj, 0x218, 0);
    DS_FIELD_W(u32, obj, 0x21c, 0);
    DS_FIELD_W(u8, obj, 0x221, 0);
    DS_FIELD_W(u8, obj, 0x222, 0);
    if (kind == 0x17fu) {
        DS_FIELD_W(u8, obj, 0x1bc, 1);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 0, 1, 0);
    } else {
        DS_FIELD_W(u8, obj, 0x1bc, 0);
        if (DS_FIELD_R(u16, obj, 0x212) == 0x14u) {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 0, 1, 0);
        } else {
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8b, 0, 1, 0);
        }
    }
    DS_FIELD_W(u32, obj, 0x84, 0xc);
    if (kind == 0x126u) {
        DS_FIELD_W(ds_ptr, obj, 0x18, DS_ADDR(func_02023b4c));
    } else {
        DS_FIELD_W(ds_ptr, obj, 0x10, DS_ADDR(func_02023b1c));
    }
    return obj;
}
