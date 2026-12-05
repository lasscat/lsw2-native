/* Converted from lsw2-cpp (func_0201e2ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_0201e2ec(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(u32, obj, 0x0, DS_ADDR(data_020fd330));
    if (kind == 0x86u || kind == 0x146u) {
        DS_FIELD_W(u8, obj, 0x1bc, 0);
        DS_FIELD_W(u8, obj, 0x216, 1);
    } else {
        DS_FIELD_W(u8, obj, 0x1bc, 1);
        DS_FIELD_W(u8, obj, 0x216, 0);
    }
    DS_FIELD_W(u16, obj, 0x1be, 0x96);
    DS_FIELD_W(u32, obj, 0x84, 0x16);
    DS_FIELD_W(ds_ptr, obj, 0x14, DS_ADDR(func_0201e67c));
    DS_FIELD_W(ds_ptr, obj, 0x18, DS_ADDR(func_0201e5d8));
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
    if (kind == 0x9au) {
        DS_FIELD_R(u16, obj, 0x1a8) |= 0x1000u;
    }
    return obj;
}
