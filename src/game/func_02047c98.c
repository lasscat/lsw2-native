/* Converted from lsw2-cpp (func_02047c98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_02047c98(ds_ptr obj) {
    DS_FIELD_W(u8, obj, 0xd, 0);
    DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, obj, 0x4), 0x1a8) |= 0x80;
    if (DS_FIELD_R(u8, obj, 0xe) == 0) {
        DS_VCALL(DS_FIELD_R(ds_ptr, obj, 0x4), 0x24u,
                 void (*)(ds_ptr, u32, u32, u32, u32),
                 DS_FIELD_R(ds_ptr, obj, 0x4), 0x1du, 0u, 1u, 0u);
    } else {
        DS_VCALL(DS_FIELD_R(ds_ptr, obj, 0x4), 0x24u,
                 void (*)(ds_ptr, u32, u32, u32, u32),
                 DS_FIELD_R(ds_ptr, obj, 0x4), 0x1eu, 0u, 1u, 0u);
    }
    s32 p = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xAD0), 0x10);
    if (p == 0) {
        return;
    }
    u32 v = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, obj, 0x4), 0x5da);
    if (v >= 4) {
        return;
    }
    func_0209d134(p, (u8) v);
}
