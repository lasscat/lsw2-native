/* Converted from lsw2-cpp (func_020215a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

// The class vtable of this object type; it stays in the ROM data.

ds_ptr func_020215a0(ds_ptr obj, s32 arg1) {
    func_02011384(obj, arg1);
    DS_FIELD_W(ds_ptr, obj, 0, (void *) DS_ADDR(data_020fd6d8));
    DS_FIELD_W(u8, obj, 0x1bc, 0);
    DS_FIELD_W(u16, obj, 0x1be, 0x96);
    DS_FIELD_W(u8, obj, 0x216, 1);

    if (arg1 == 0x73 || arg1 == 0xa9 || arg1 == 0x8d || arg1 == 0x141 || arg1 == 0x143) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
    }

    if (arg1 == 0xb4) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x59, 0, 1, 0);
    }

    if (arg1 == 0x16c || arg1 == 0x16d || arg1 == 0x16e || arg1 == 0x16f || arg1 == 0x14e) {
        DS_FIELD_W(u32, obj, 0x84, 0x1b);
        DS_FIELD_W(u32, obj, 0x18, (u32) (void *) func_02021b6c);
    }

    if (arg1 == 0x72) {
        DS_FIELD_R(u32, obj, 8) &= ~0x1000000;
    }

    if (arg1 == 0x136) {
        DS_FIELD_W(u32, obj, 0x84, 0x1c);
    }

    return obj;
}
