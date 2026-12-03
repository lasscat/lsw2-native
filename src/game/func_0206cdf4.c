/* Converted from lsw2-cpp (func_0206cdf4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206cdf4(ds_ptr arg0) {
    s32 var_r4;
    s32 var_r5;
    ds_ptr var_r6;

    var_r4 = func_02053b14(arg0 + 0x54);
    var_r5 = 0;
    if ((s32) DS_FIELD_R(s32, arg0, 0x64) <= 0) {
        return;
    }
    var_r6 = arg0 + 0x80;
    do {
        MI_Copy64B(var_r6, var_r4);
        var_r5 += 1;
        var_r4 += 0x40;
        var_r6 += 0x40;
    } while (var_r5 < (s32) DS_FIELD_R(s32, arg0, 0x64));
}
