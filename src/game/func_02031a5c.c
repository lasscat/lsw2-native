/* Converted from lsw2-cpp (func_02031a5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02031a5c(ds_ptr arg0, s32 arg1, s32 arg2) {
    func_0202f864(arg0, arg1, arg2, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdda8));
    DS_FIELD_W(s16, arg0, 0x30, 0);
    DS_FIELD_W(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x120, arg0);
    func_020c3c34(DS_FIELD_R(ds_ptr, arg0, 4) + 0xF4, DS_ADDR(func_02031e64), 0, 6, 2);
    return arg0;
}
