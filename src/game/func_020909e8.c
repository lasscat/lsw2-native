/* Converted from lsw2-cpp (func_020909e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020909e8(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 var_r1;

    if (arg2 != 0) {
        var_r1 = DS_FIELD_R(s32, arg0, 0x3CC) | (1 << arg1);
    } else {
        var_r1 = DS_FIELD_R(s32, arg0, 0x3CC) & ~(1 << arg1);
    }
    DS_FIELD_W(s32, arg0, 0x3CC, var_r1);
    func_02090228(arg0);
}
