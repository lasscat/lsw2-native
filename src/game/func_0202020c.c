/* Converted from lsw2-cpp (func_0202020c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202020c(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32)transform);
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fd538));
    DS_FIELD_W(s32, obj, 0x224, 0);
    DS_FIELD_W(s16, obj, 0x1BE, 0x78);
    DS_FIELD_W(s8, obj, 0x1BC, 0);
    DS_FIELD_W(s32, obj, 0x218, 0);
    DS_FIELD_W(s32, obj, 0x21C, 0);
    if (kind == 0x185u) {
        func_020202bc(obj);
    } else if (kind != 0x57u) {
        DS_FIELD_W(s8, obj, 0x1BC, 2);
    } else {
        DS_FIELD_W(s8, obj, 0x1BC, 6);
        func_020202bc(obj);
    }
    return obj;
}
