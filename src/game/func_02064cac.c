/* Converted from lsw2-cpp (func_02064cac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02064cac(s32 arg0, u32 arg1, s32 arg2, s32 arg3) {
    u32 var_r1;

    if (arg1 == 0) {
        return;
    }
    if (arg2 == 1) {
        var_r1 = arg1 >> 5;
    } else {
        var_r1 = arg1 >> 6;
    }
    func_02064dec(arg0, (u16) var_r1, arg3);
}
