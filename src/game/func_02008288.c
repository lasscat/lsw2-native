/* Converted from lsw2-cpp (func_02008288) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02008288(s32 arg0, s32 arg1, s32 arg2) {
    s8 var_r2;

    if (arg2 != 0) {
        var_r2 = 1;
    } else {
        var_r2 = 0;
    }
    DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, (arg0 + (arg1 * 4)), 0x10), 0x26, var_r2);
}
