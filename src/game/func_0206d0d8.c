/* Converted from lsw2-cpp (func_0206d0d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0206d0d8(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(s32, arg0, 0, DS_ADDR(data_020fe870));
    DS_FIELD_W(s32, arg0, 4, arg1);
    func_020601f4(DS_ADDR(data_02102900), arg0, DS_FIELD_R(s32, arg0, 4));
    return arg0;
}
