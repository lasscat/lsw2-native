/* Converted from lsw2-cpp (func_020215a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// The class vtable of this object type; it stays in the ROM data.

ds_ptr func_020215a0(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fd6d8));
    DS_FIELD_W(u8, obj, 0x1bc, 0);
    DS_FIELD_W(u16, obj, 0x1be, 0x96);
    DS_FIELD_W(u8, obj, 0x216, 1);

    if (kind == 0x73u || kind == 0xa9u || kind == 0x8du || kind == 0x141u || kind == 0x143u) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
    }

    if (kind == 0xb4u) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x59, 0, 1, 0);
    }

    if (kind == 0x16cu || kind == 0x16du || kind == 0x16eu || kind == 0x16fu || kind == 0x14eu) {
        DS_FIELD_W(u32, obj, 0x84, 0x1b);
        DS_FIELD_W(ds_ptr, obj, 0x18, DS_ADDR(func_02021b6c));
    }

    if (kind == 0x72u) {
        DS_FIELD_R(u32, obj, 8) &= ~0x1000000u;
    }

    if (kind == 0x136u) {
        DS_FIELD_W(u32, obj, 0x84, 0x1c);
    }

    return obj;
}
