/* Converted from lsw2-cpp (func_02021c00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_02021c00(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32) transform);
    DS_FIELD_W(u32, obj, 0x0, (u32) DS_ADDR(data_020fd740));
    DS_FIELD_W(u8, obj, 0x1bc, 0);
    DS_FIELD_W(u16, obj, 0x1be, 0x96);
    if (kind == 0x81u) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
    } else if (kind == 0x82u) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 0, 1, 0);
    } else {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x58, 0, 1, 0);
    }
    return obj;
}
