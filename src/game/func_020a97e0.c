/* Converted from lsw2-cpp (func_020a97e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020a97e0(s32 arg0, ds_ptr arg1, ds_ptr arg2) {
    s32 temp_r1;
    s32 temp_r3;

    temp_r3 = ((s32) DS_FIELD_R(s32, arg2, 0) >> 0xC) - DS_FIELD_R(s16, arg1, 0);
    temp_r1 = ((s32) DS_FIELD_R(s32, arg2, 8) >> 0xC) - DS_FIELD_R(s16, arg1, 4);
    return (temp_r1 * temp_r1) + (temp_r3 * temp_r3);
}
