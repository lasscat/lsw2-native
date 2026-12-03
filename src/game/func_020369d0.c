/* Converted from lsw2-cpp (func_020369d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020369d0(ds_ptr arg0) {
    void **var_r2;
    ds_ptr temp_r1;
    void *var_r3;
    void **var_r2_2;
    ds_ptr temp_r1_2;
    void *var_r3_2;

    var_r2 = DS_FIELD_R(ds_ptr, arg0, 0x18);
    if (var_r2 != NULL) {
        var_r3  = *var_r2;
        temp_r1 = arg0 + 0x18;
        if (var_r3 != temp_r1) {
            do {
                var_r2 = var_r3 + 4;
                var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
            } while (var_r3 != temp_r1);
        }
        *var_r2 = DS_FIELD_R(ds_ptr, arg0, 0x1C);
    }
    var_r2_2 = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (var_r2_2 == NULL) {
        return arg0;
    }
    var_r3_2  = *var_r2_2;
    temp_r1_2 = arg0 + 0x10;
    if (var_r3_2 != temp_r1_2) {
        do {
            var_r2_2 = var_r3_2 + 4;
            var_r3_2 = DS_FIELD_R(ds_ptr, var_r3_2, 4);
        } while (var_r3_2 != temp_r1_2);
    }
    *var_r2_2 = DS_FIELD_R(ds_ptr, arg0, 0x14);
    return arg0;
}
