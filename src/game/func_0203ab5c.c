/* Converted from lsw2-cpp (func_0203ab5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203ab5c(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    ds_ptr var_r2;
    ds_ptr temp_r3;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    var_r2                         = arg2;
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe144));
    if (var_r2 != 0) {
        var_r2 = (u32)var_r2 + 4;
    }
    temp_r3 = (u32)arg0 + 0x10;
    if (var_r2 != 0) {
        DS_FIELD_W(ds_ptr, temp_r3, 0, var_r2);
        DS_FIELD_W(ds_ptr, temp_r3, 4, DS_FIELD_R(ds_ptr, var_r2, 0));
        DS_FIELD_W(ds_ptr, var_r2, 0, temp_r3);
    } else {
        DS_FIELD_W(ds_ptr, temp_r3, 0, 0);
        DS_FIELD_W(ds_ptr, temp_r3, 4, 0);
    }
    DS_FIELD_W(s32, arg0, 0x1C, 0);
}
