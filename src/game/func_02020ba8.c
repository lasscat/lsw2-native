/* Converted from lsw2-cpp (func_02020ba8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Entity to DS_VCALL */

ds_ptr func_02020ba8(ds_ptr obj, s32 arg) {
    func_02011384(obj, arg);
    DS_FIELD_W(u32, obj, 0x0, DS_ADDR(data_020fd608));
    DS_FIELD_W(u32, obj, 0x218, 0);
    DS_FIELD_W(u32, obj, 0x21c, 0);
    if (arg == 0x13f) {
        DS_FIELD_W(u8, obj, 0x1bc, 7);
    } else {
        DS_FIELD_W(u8, obj, 0x1bc, 0);
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
    DS_FIELD_W(u32, obj, 0x84, 0x1b);
    DS_FIELD_W(u32, obj, 0x18, (u32) func_02020e4c);
    return obj;
}
