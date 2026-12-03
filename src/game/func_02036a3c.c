/* Converted from lsw2-cpp (func_02036a3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02036a3c(ds_ptr arg0) {
    void **var_r1;
    void **var_r1_2;
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    void *var_r2;
    void *var_r2_2;

    var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x18);
    if (var_r1 != NULL) {
        var_r2  = *var_r1;
        temp_r0 = arg0 + 0x18;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = var_r2 + 4;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        *var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x1C);
    }
    var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (var_r1_2 != NULL) {
        var_r2_2  = *var_r1_2;
        temp_r0_2 = arg0 + 0x10;
        if (var_r2_2 != temp_r0_2) {
            do {
                var_r1_2 = var_r2_2 + 4;
                var_r2_2 = DS_FIELD_R(ds_ptr, var_r2_2, 4);
            } while (var_r2_2 != temp_r0_2);
        }
        *var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x14);
    }
    func_0205e84c(arg0);
    return arg0;
}
