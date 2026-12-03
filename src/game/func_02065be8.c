/* Converted from lsw2-cpp (func_02065be8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02065be8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 var_r6;
    s32 var_r7;
    u32 temp_r0;
    u32 temp_r0_2;

    var_r7 = arg2;
    var_r6 = arg3;
    if (arg5 == 1) {
        temp_r0 = func_02065840(arg0, arg4) + 1;
        var_r7 -= (s32) (temp_r0 + (temp_r0 >> 0x1F)) >> 1;
    } else if (arg5 == 2) {
        var_r7 -= func_02065840(arg0, arg4);
    }
    if (arg5 == 4) {
        temp_r0_2 = func_020658c8(arg0, arg4) + 1;
        var_r6 -= (s32) (temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1;
    } else if (arg5 == 8) {
        var_r6 -= func_020658c8(arg0, arg4);
    }
    func_02065c90(arg0, arg1, var_r7, var_r6, arg4);
}
