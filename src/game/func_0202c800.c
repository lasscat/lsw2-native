/* Converted from lsw2-cpp (func_0202c800) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202c800(s32 arg0, ds_ptr arg1) {
    u32 temp_r6;
    ds_ptr temp_r5;
    ds_ptr var_r1;
    ds_ptr var_r5;

    temp_r6 = DS_FIELD_R(s32, arg1, 4);
    var_r1  = func_0202c8b4(arg0, arg1, (s32)temp_r6, 0);
    if (var_r1 != 0) {
        do {
            temp_r5 = var_r1;
            var_r1  = func_0202c8b4(arg0, var_r1, (s32)temp_r6, 0);
        } while (var_r1 != 0);
        func_0202c800(arg0, temp_r5);
        return;
    }
    if (func_0202c948(arg0, (s32)temp_r6) == 0) {
        return;
    }
    var_r5 = func_0202c8b4(arg0, arg1, (s32)temp_r6, 1);
    if (var_r5 == 0) {
        return;
    }
    do {
        func_0202c800(arg0, var_r5);
        var_r5 = func_0202c8b4(arg0, var_r5, (s32)temp_r6, 1);
    } while (var_r5 != 0);
}
