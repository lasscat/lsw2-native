/* Converted from lsw2-cpp (func_0204890c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0204890c(ds_ptr arg0, s32 arg1, s32 arg2) {
    func_0202f864(arg0, arg1, arg2, 1);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe3cc));
    DS_FIELD_W(s8, arg0, 0x30, 0);
    DS_FIELD_W(s32, arg0, 0x34, 0);
    return arg0;
}
