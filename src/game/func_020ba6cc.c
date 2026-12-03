/* Converted from lsw2-cpp (func_020ba6cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ba6cc(ds_ptr arg0, s32 arg1, u32 arg2) {
    s32 var_r4;
    u32 temp_r2;
    u32 temp_r3;

    temp_r2 = DS_FIELD_R(u32, arg0, 4);
    if (DS_FIELD_R(u8, arg0, 0x2C) == 1) {
        var_r4 = 2;
    } else {
        var_r4 = 1;
    }
    if (temp_r2 == 0) {
        func_0205e6e0(arg1, (var_r4 * (DS_FIELD_R(s32, arg0, 8) - arg2)) + DS_FIELD_R(s32, arg0, 0), arg2 * var_r4);
        return;
    }
    if (temp_r2 < arg2) {
        func_0205e6e0(arg1, (var_r4 * ((DS_FIELD_R(s32, arg0, 8) + temp_r2) - arg2)) + DS_FIELD_R(s32, arg0, 0),
                      var_r4 * (arg2 - temp_r2));
        temp_r3 = DS_FIELD_R(u32, arg0, 4);
        func_0205e6e0((var_r4 * (arg2 - temp_r3)) + arg1, DS_FIELD_R(s32, arg0, 0), temp_r3 * var_r4);
        return;
    }
    func_0205e6e0(arg1, (var_r4 * (temp_r2 - arg2)) + DS_FIELD_R(s32, arg0, 0), arg2 * var_r4);
}
