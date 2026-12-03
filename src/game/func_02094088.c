/* Converted from lsw2-cpp (func_02094088) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02094088(ds_ptr arg0, s8 arg1, s8 arg2, s8 arg3) {
    func_020626d8(arg0, 1);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff7d4));
    DS_FIELD_W(s8, arg0, 6, arg1);
    DS_FIELD_W(s8, arg0, 7, arg2);
    DS_FIELD_W(s8, arg0, 8, arg3);
    return arg0;
}
