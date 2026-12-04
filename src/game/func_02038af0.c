/* Converted from lsw2-cpp (func_02038af0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02038af0(ds_ptr arg0, s32 arg1, s32 arg2, s8 arg3) {
    s32 temp_r0;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe0b4));
    DS_FIELD_W(s32, arg0, 0x10, arg2);
    DS_FIELD_W(s32, arg0, 0x14, 0);
    DS_FIELD_W(s32, arg0, 0x18, 0);
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    DS_FIELD_W(s32, arg0, 0x20, 0);
    DS_FIELD_W(s32, arg0, 0x24, 0);
    DS_FIELD_W(s32, arg0, 0x28, 0);
    DS_FIELD_W(s32, arg0, 0x2C, 0);
    DS_FIELD_W(s32, arg0, 0x30, 0);
    DS_FIELD_W(s32, arg0, 0x34, 0);
    DS_FIELD_W(s32, arg0, 0x38, 0);
    DS_FIELD_W(s32, arg0, 0x3C, 0);
    DS_FIELD_W(s32, arg0, 0x40, 0);
    DS_FIELD_W(s32, arg0, 0x44, 0);
    DS_FIELD_W(s32, arg0, 0x48, 0);
    DS_FIELD_W(s32, arg0, 0x4C, 0);
    DS_FIELD_W(s32, arg0, 0x50, 0);
    DS_FIELD_W(s32, arg0, 0x54, 0);
    DS_FIELD_W(s32, arg0, 0x58, 0);
    DS_FIELD_W(s32, arg0, 0x5C, 0);
    DS_FIELD_W(s32, arg0, 0x64, 0);
    DS_FIELD_W(s32, arg0, 0x68, 0);
    DS_FIELD_W(s8, arg0, 0x6C, arg3);
    temp_r0                        = func_02017800(DS_FIELD_R(s32, arg0, 0x10), 0);
    DS_FIELD_W(s32, arg0, 0x14, temp_r0);
    DS_FIELD_W(s32, arg0, 0x18, func_02017820(temp_r0, DS_FIELD_R(s32, arg0, 0x10)));
    return arg0;
}
