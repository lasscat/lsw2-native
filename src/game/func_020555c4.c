/* Converted from lsw2-cpp (func_020555c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020555c4(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    s32 temp_r0;

    DS_FIELD_W(s32, arg0, 0, arg1);
    temp_r0                      = (s32) DS_FIELD_R(s32, arg2, 0) >> (func_0201aaec() + 5);
    DS_FIELD_W(s32, arg0, 0xC, temp_r0);
    DS_FIELD_W(s32, arg0, 4, temp_r0);
    DS_FIELD_W(s32, arg0, 0x10, (s32) ((s32) DS_FIELD_R(s32, arg2, 4) >> (func_0201aaec() + 5)));
    DS_FIELD_W(s32, arg0, 8, (s32) ((s32) DS_FIELD_R(s32, arg2, 0x10) >> (func_0201aaec() + 5)));
    DS_FIELD_W(s32, arg0, 0x14, (s32) ((s32) DS_FIELD_R(s32, arg2, 0x14) >> (func_0201aaec() + 5)));
    return arg0;
}
