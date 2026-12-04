/* Converted from lsw2-cpp (func_0202cb90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202cb90(ds_ptr arg0, s32 arg1, s8 arg2) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdc50));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 8, arg2);
    DS_FIELD_W(s8, arg0, 9, 0);
    DS_FIELD_W(s8, arg0, 0xA, 1);
    return arg0;
}
