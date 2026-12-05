/* Converted from lsw2-cpp (func_0202c374) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202c374(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r1;
    ds_ptr var_r2;
    ds_ptr var_r4;
    ds_ptr var_r5;

    var_r5 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r5 != 0) {
        var_r5 = (ds_ptr) ((u32) var_r5 - 4);
    }
    var_r4 = var_r5;
    if (var_r5 == 0) {
        return;
    }
    do {
        var_r2  = var_r4;
        var_r4  = func_0202c710(arg0, var_r5, var_r4, arg1);
        temp_r1 = DS_FIELD_R(ds_ptr, var_r2, 4);
        if (DS_FIELD_R(s32, temp_r1, 8) == arg1) {
            DS_FIELD_R(u8, temp_r1, 0xc) |= 1;
            func_0202c374(arg0, (s32) temp_r1);
        }
    } while (var_r4 != 0);
}
