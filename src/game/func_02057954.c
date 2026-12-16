/* Converted from lsw2-cpp (func_02057954) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057954(s32 arg0, ds_ptr arg1) {
    volatile s32 spC;
    volatile s32 sp8;
    volatile s32 sp4;
    volatile s32 sp0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s8 var_r4;
    u8 temp_r5;
    u8 temp_r5_2;

    temp_r5                                  = DS_FIELD_R(u8, arg1, 8);
    DS_FIELD_W(u8, game_camera_get(), 0x290, temp_r5);
    temp_r0                                  = DS_FIELD_R(u16, arg1, 2) << 0xC;
    spC                                      = temp_r0;
    DS_FIELD_W(s32, game_camera_get(), 0x284, spC);
    temp_r0_2                                = DS_FIELD_R(u16, arg1, 0) << 0xC;
    sp8                                      = temp_r0_2;
    DS_FIELD_W(s32, game_camera_get(), 0x280, sp8);
    temp_r0_3                                = DS_FIELD_R(u16, arg1, 6) << 0xC;
    sp4                                      = temp_r0_3;
    DS_FIELD_W(s32, game_camera_get(), 0x28C, sp4);
    temp_r0_4                                = DS_FIELD_R(u16, arg1, 4) << 0xC;
    sp0                                      = temp_r0_4;
    DS_FIELD_W(s32, game_camera_get(), 0x288, sp0);
    temp_r5_2                                = DS_FIELD_R(u8, arg1, 9);
    DS_FIELD_W(u8, game_camera_get(), 0x291, temp_r5_2);
    if (DS_FIELD_R(u8, arg1, 0xA) != 0) {
        var_r4 = 1;
    } else {
        var_r4 = 0;
    }
    DS_FIELD_W(s8, game_camera_get(), 0x292, var_r4);
}
