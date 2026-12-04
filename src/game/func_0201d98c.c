/* Converted from lsw2-cpp (func_0201d98c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201d98c(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32) transform);
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fd260));
    DS_FIELD_W(s8, obj, 0x1BC, 0);
    DS_FIELD_W(s16, obj, 0x1BE, 0x96);
    DS_FIELD_W(s32, obj, 0x84, 0x16);
    DS_FIELD_W(ds_ptr, obj, 0x14, DS_ADDR(func_0201db50));
    DS_FIELD_W(ds_ptr, obj, 0x18, DS_ADDR(func_0201db00));
    func_02001990(obj, 1);
    DS_FIELD_W(s32, obj, 8, (s32) (DS_FIELD_R(s32, obj, 8) & ~1));
    DS_FIELD_W(s8, obj, 0x216, 0);
    return obj;
}
