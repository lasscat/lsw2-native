/* Converted from lsw2-cpp (func_020240b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020240b0(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32) transform);
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fd948));
    DS_FIELD_W(s32, obj, 0x21C, 0);
    DS_FIELD_W(s32, obj, 0x220, 0);
    DS_FIELD_W(s8, obj, 0x225, 0);
    DS_FIELD_W(ds_ptr, obj, 0x10, DS_ADDR(func_02024394));
    if (kind == 0x188u) {
        DS_FIELD_W(s32, obj, 8, (s32) (DS_FIELD_R(s32, obj, 8) & ~1));
    }
    return obj;
}
