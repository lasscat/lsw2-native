/* Converted from lsw2-cpp (func_0206d10c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0206d10c(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe870));
    func_020601f4(DS_ADDR(data_02102900), 0, DS_FIELD_R(s32, arg0, 4));
    return arg0;
}
