/* Converted from lsw2-cpp (func_02065be8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02065be8(ds_ptr ctx, s32 tile, s32 x, s32 y, ds_ptr text, s32 align) {
    s32 var_r6;
    s32 var_r7;
    u32 temp_r0;
    u32 temp_r0_2;

    var_r7 = x;
    var_r6 = y;
    if (align == 1) {
        temp_r0 = (u32)(func_02065840(ctx, text) + 1);
        var_r7 -= (s32)(temp_r0 + (temp_r0 >> 0x1F)) >> 1;
    } else if (align == 2) {
        var_r7 -= func_02065840(ctx, text);
    }
    if (align == 4) {
        temp_r0_2 = (u32)(func_020658c8(ctx, text) + 1);
        var_r6 -= (s32)(temp_r0_2 + (temp_r0_2 >> 0x1F)) >> 1;
    } else if (align == 8) {
        var_r6 -= func_020658c8(ctx, text);
    }
    return func_02065c90(ctx, tile, var_r7, var_r6, text);
}
