/* Converted from lsw2-cpp (func_02012004) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02012004(ds_ptr arg0) {
    ds_ptr var_r1;
    ds_ptr var_r1_2;
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r1;
    ds_ptr var_r2;
    ds_ptr var_r2_2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcfb8));
    temp_r1 = DS_FIELD_R(ds_ptr, arg0, 0x1C4);
    if (temp_r1 != 0) {
        DS_FIELD_W(s32, temp_r1, 0x384, (s32) (DS_FIELD_R(s32, temp_r1, 0x384) | 0x80000000));
    }
    var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
    if (var_r1 != 0) {
        var_r2  = DS_FIELD_R(ds_ptr, var_r1, 0);
        temp_r0 = arg0 + 0x1D0;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = var_r2 + 4;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        DS_FIELD_W(ds_ptr, var_r1, 0, DS_FIELD_R(ds_ptr, arg0, 0x1D4));
    }
    var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x1C8);
    if (var_r1_2 != 0) {
        var_r2_2  = DS_FIELD_R(ds_ptr, var_r1_2, 0);
        temp_r0_2 = arg0 + 0x1C8;
        if (var_r2_2 != temp_r0_2) {
            do {
                var_r1_2 = var_r2_2 + 4;
                var_r2_2 = DS_FIELD_R(ds_ptr, var_r2_2, 4);
            } while (var_r2_2 != temp_r0_2);
        }
        DS_FIELD_W(ds_ptr, var_r1_2, 0, DS_FIELD_R(ds_ptr, arg0, 0x1CC));
    }
    func_020100a4(arg0);
    func_0205e84c(arg0);
    return arg0;
}
