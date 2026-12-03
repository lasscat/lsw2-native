/* Converted from lsw2-cpp (func_020ab900) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ab900(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_r4;

    var_r4 = 0;
    if (DS_GLOBAL(s32, data_027e02a8) & (4 << DS_GLOBAL(s32, data_027e02a4))) {
        DS_GLOBAL(s32, data_027e02a8) |= 0x80;
        var_r4 = 1;
    }
    func_02065188(arg2, arg1, var_r4);
    DS_GLOBAL(s32, data_027e02a8) &= ~0x80;
    return var_r4;
}
