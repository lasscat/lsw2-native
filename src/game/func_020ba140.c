/* Converted from lsw2-cpp (func_020ba140) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020ba140(ds_ptr arg0) {
    s32 saved_reg_r10;
    s32 saved_reg_r11;
    s32 saved_reg_r5;
    s32 saved_reg_r6;
    s32 saved_reg_r7;
    s32 sp0;
    s32 temp_r0;
    s32 temp_r2;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r10;
    s32 var_r11;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    u8 temp_r1;
    u8 temp_r8;

    var_r5  = saved_reg_r5;
    var_r6  = saved_reg_r6;
    var_r7  = saved_reg_r7;
    var_r10 = saved_reg_r10;
    var_r11 = saved_reg_r11;
    temp_r3 = ((s32) (u16) (((u32) (DS_FIELD_R(u16, arg0, 6) << 0xF) / (u32) DS_FIELD_R(u32, arg0, 8)) * 2) >> 4) * 2;
    temp_r8 = DS_FIELD_R(u8, arg0, 4);
    temp_r4 = *DS_PTR(s16, DS_ADDR(data_020f88c4) + ((temp_r3 + 1) * 2)) * 4;
    temp_r0 = (s32) (*DS_PTR(s16, DS_ADDR(data_020f88c4) + (temp_r3 * 2)) * 4) / (s32) temp_r8;
    temp_r1 = DS_FIELD_R(u8, arg0, 0);
    switch (temp_r1) {
        default:
            break;
        case 3:
            var_r7  = 0x4000 - temp_r4;
            var_r6  = var_r7 >> 1;
            sp0     = var_r6;
            var_r5  = temp_r0 + 0x4000;
            var_r11 = 0 - (temp_r4 * 2);
            var_r10 = 0x4000 - temp_r0;
            break;
        case 4:
            temp_r2 = temp_r4 + 0x4000;
            var_r6  = temp_r2 >> 1;
            sp0     = var_r6;
            var_r7  = 0 - temp_r2;
            var_r5  = temp_r0 + 0x4000;
            var_r11 = 0 - (temp_r4 * 2);
            var_r10 = 0x4000 - temp_r0;
            break;
        case 5:
            var_r6  = temp_r8 * temp_r0;
            sp0     = (0 - temp_r8) * temp_r0;
            var_r5  = temp_r0 + 0x4000;
            var_r11 = 0 - (temp_r4 * 2);
            var_r10 = 0x4000 - temp_r0;
            var_r7  = 0;
            break;
        case 6:
            var_r7  = 0 - (temp_r4 * 2);
            var_r6  = 0x4000;
            sp0     = 0x4000;
            var_r11 = var_r7;
            var_r5  = temp_r0 + 0x4000;
            var_r10 = 0x4000 - temp_r0;
            break;
    }
    DS_FIELD_W(s16, arg0, 0xC, (s16) ((s32) (var_r6 << 0xE) / var_r5));
    DS_FIELD_W(s16, arg0, 0xE, (s16) ((s32) (var_r7 << 0xE) / var_r5));
    DS_FIELD_W(s16, arg0, 0x10, (s16) ((s32) (sp0 << 0xE) / var_r5));
    DS_FIELD_W(s16, arg0, 0x12, (s16) ((s32) ((0 - var_r11) << 0xE) / var_r5));
    DS_FIELD_W(s16, arg0, 0x14, (s16) ((s32) ((0 - var_r10) << 0xE) / var_r5));
}
