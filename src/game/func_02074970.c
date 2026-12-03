/* Converted from lsw2-cpp (func_02074970) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02074970(s32 arg0, ds_ptr arg1, s32 arg2, s32 arg3) {
    s32 var_r4;

    var_r4 = func_02062a7c(arg2, arg3);
    if (func_02062b3c(0x32) != 0) {
        var_r4 *= -1;
    }
    DS_FIELD_W(s32, arg1, 4, (s32) (DS_FIELD_R(s32, arg1, 4) + (var_r4 << 0xC)));
}
