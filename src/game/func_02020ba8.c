/* Converted from lsw2-cpp (func_02020ba8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02020ba8(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(ds_ptr, obj, 0x0, DS_ADDR(data_020fd608));
    DS_FIELD_W(u32, obj, 0x218, 0u);
    DS_FIELD_W(u32, obj, 0x21c, 0u);
    if (kind == 0x13fu) {
        DS_FIELD_W(u8, obj, 0x1bc, 7u);
    } else {
        DS_FIELD_W(u8, obj, 0x1bc, 0u);
    }
    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 1, 1, 0);
    DS_FIELD_W(u32, obj, 0x84, 0x1bu);
    DS_FIELD_W(ds_ptr, obj, 0x18, DS_ADDR(func_02020e4c));
    return obj;
}
