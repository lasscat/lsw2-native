/* Converted from lsw2-cpp (func_0209413c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0209413c(ds_ptr arg0, s8 arg1, s32 arg2, s32 arg3, u8 arg4) {
    func_02094088(arg0, arg2, arg3, arg4);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff7a4));
    DS_FIELD_W(s8, arg0, 9, arg1);
    return arg0;
}
