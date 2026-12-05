/* Converted from lsw2-cpp (func_020369d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020369d0(ds_ptr arg0) {
    ds_ptr var_r2;
    ds_ptr temp_r1;
    ds_ptr var_r3;
    ds_ptr value;
    ds_ptr var_r2_2;
    ds_ptr temp_r1_2;
    ds_ptr var_r3_2;
    ds_ptr value_2;

    var_r2 = DS_FIELD_R(ds_ptr, arg0, 0x18u);
    if (var_r2 != 0u) {
        var_r3  = DS_FIELD_R(ds_ptr, var_r2, 0x0u);
        temp_r1 = arg0 + 0x18u;
        if (var_r3 != temp_r1) {
            do {
                var_r2 = var_r3 + 4u;
                var_r3 = DS_FIELD_R(ds_ptr, var_r3, 0x4u);
            } while (var_r3 != temp_r1);
        }
        value = DS_FIELD_R(ds_ptr, arg0, 0x1cu);
        DS_FIELD_W(ds_ptr, var_r2, 0x0u, value);
    }
    var_r2_2 = DS_FIELD_R(ds_ptr, arg0, 0x10u);
    if (var_r2_2 == 0u) {
        return arg0;
    }
    var_r3_2  = DS_FIELD_R(ds_ptr, var_r2_2, 0x0u);
    temp_r1_2 = arg0 + 0x10u;
    if (var_r3_2 != temp_r1_2) {
        do {
            var_r2_2 = var_r3_2 + 4u;
            var_r3_2 = DS_FIELD_R(ds_ptr, var_r3_2, 0x4u);
        } while (var_r3_2 != temp_r1_2);
    }
    value_2 = DS_FIELD_R(ds_ptr, arg0, 0x14u);
    DS_FIELD_W(ds_ptr, var_r2_2, 0x0u, value_2);
    return arg0;
}
