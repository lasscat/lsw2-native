/* Converted from lsw2-cpp (func_02036a3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02036a3c(ds_ptr arg0) {
    ds_ptr var_r1;
    ds_ptr var_r1_2;
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr var_r2;
    ds_ptr var_r2_2;
    ds_ptr value;
    ds_ptr value_2;

    var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x18u);
    if (var_r1 != 0u) {
        var_r2  = DS_FIELD_R(ds_ptr, var_r1, 0x0u);
        temp_r0 = arg0 + 0x18u;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = var_r2 + 4u;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 0x4u);
            } while (var_r2 != temp_r0);
        }
        value = DS_FIELD_R(ds_ptr, arg0, 0x1cu);
        DS_FIELD_W(ds_ptr, var_r1, 0x0u, value);
    }
    var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x10u);
    if (var_r1_2 != 0u) {
        var_r2_2  = DS_FIELD_R(ds_ptr, var_r1_2, 0x0u);
        temp_r0_2 = arg0 + 0x10u;
        if (var_r2_2 != temp_r0_2) {
            do {
                var_r1_2 = var_r2_2 + 4u;
                var_r2_2 = DS_FIELD_R(ds_ptr, var_r2_2, 0x4u);
            } while (var_r2_2 != temp_r0_2);
        }
        value_2 = DS_FIELD_R(ds_ptr, arg0, 0x14u);
        DS_FIELD_W(ds_ptr, var_r1_2, 0x0u, value_2);
    }
    func_0205e84c(arg0);
    return arg0;
}
