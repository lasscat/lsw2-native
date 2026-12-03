/* Converted from lsw2-cpp (func_02094244) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02094244(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    func_02094088(arg0, arg2, arg3, arg4);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff7c8));
    DS_FIELD_W(s32, arg0, 0xC, arg1);
    return arg0;
}
