/* Converted from lsw2-cpp (func_02091dc4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02091dc4(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 temp_r0;
    u8 temp_r1;
    u8 temp_r2;
    ds_ptr var_r5;

    if (arg1 == 0) {
        return;
    }
    var_r5 = func_02095f90(arg0 + 0x61Cu, arg1);
    if (var_r5 == 0u) {
        return;
    }
    do {
        temp_r2 = DS_FIELD_R(u8, var_r5, 1);
        temp_r1 = DS_FIELD_R(u8, var_r5, 0);
        temp_r0 = DS_FIELD_R(s32, arg0, 0x3C);
        if (temp_r2 != 0xFFu) {
            func_02075524(temp_r0, temp_r1, temp_r2, arg2);
        } else {
            func_02075540(temp_r0, temp_r1, arg2);
        }
        var_r5 = (ds_ptr)func_02095fa8((s32)(arg0 + 0x61Cu), var_r5);
    } while (var_r5 != 0u);
}
