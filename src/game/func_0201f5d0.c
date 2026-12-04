/* Converted from lsw2-cpp (func_0201f5d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201f5d0(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    s32 entry;

    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fd468));
    entry = DS_FIELD_R(s32, DS_ADDR(data_020f03b4), kind << 4);
    if (entry == 0x200000) {
        DS_FIELD_W(u8, obj, 0x1bc, 1u);
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0, 1, 1, 0);
        DS_FIELD_R(u16, obj, 0x14e) &= (u16)~1u;
    }
    if (kind == 0xc6u) {
        DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, 0x8a, 0, 1, 0);
    }
    return obj;
}
