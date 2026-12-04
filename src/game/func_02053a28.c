/* Converted from lsw2-cpp (func_02053a28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02053a28(s32 arg0) {
    s32 temp_r2;
    s32 temp_r3;

    temp_r3 = DS_FIELD_R(s32, arg0, 4);
    temp_r2 = DS_FIELD_R(s32, (u32)DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0) << 5), 4) & 7;
    if ((temp_r3 == 3) && ((u32) (u16) (temp_r2 + 0xFFFD) <= 1U)) {
        return 1;
    }
    if (((u32) (temp_r3 - 2) <= 1U) && (temp_r2 == 5)) {
        return 1;
    }
    if ((((u32)DS_FIELD_R(u16, func_020531d8(arg0), 0) << 0x18) >> 0x1F) != 0) {
        return 1;
    }
    return 0;
}
