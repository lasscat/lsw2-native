/* Converted from lsw2-cpp (func_0201ee44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

void func_0201ee44(ds_ptr obj) {
    u8 state = DS_FIELD_R(u8, obj, 0x1bc);
    if (state != 0 && state != 4) {
        return;
    }
    DS_FIELD_W(u8, obj, 0x1bc, 3);
    DS_FIELD_W(u32, obj, 0x8, (DS_FIELD_R(u32, obj, 0x8) | 1) & ~0x200000);
    if (DS_FIELD_R(u8, obj, 0x216) != 0) {
        DS_FIELD_W(u8, obj, 0x217, 0);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x5a, 0, 1, 0);
    } else {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x56, 0, 1, 1);
    }
}
