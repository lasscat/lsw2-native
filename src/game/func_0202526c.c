/* Converted from lsw2-cpp (func_0202526c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202526c(ds_ptr obj, u32 kind, u32 flags, ds_ptr transform) {
    func_02011384(obj, kind, flags, (s32) transform);
    DS_FIELD_W(ds_ptr, obj, 0, DS_ADDR(data_020fda18));
    DS_FIELD_W(s32, obj, 0x21C, 0);
    DS_FIELD_W(s8, obj, 0x1BC, 0);
    if (kind != 0x161u) {
        func_0202532c(obj);
    }
    return obj;
}
