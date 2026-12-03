/* Converted from lsw2-cpp (func_020341f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020341f4(ds_ptr arg0, s32 arg1, s32 arg2) {
    func_0202f864(arg0, arg1, arg2, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdf10));
    DS_FIELD_W(s8, arg0, 0x30, 0);
    DS_FIELD_W(s8, arg0, 0x31, 3);
    DS_FIELD_W(s8, arg0, 0x32, 0);
    DS_FIELD_W(s8, arg0, 0x33, 1);
    DS_FIELD_W(s8, arg0, 0x34, 0);
    DS_FIELD_W(s16, arg0, 0x36, 0);
    DS_FIELD_W(s32, arg0, 0x38, 0);
    DS_FIELD_W(s32, arg0, 0x3C, 0);
    DS_FIELD_W(s32, arg0, 0x40, 0);
    DS_FIELD_W(s16, arg0, 0x44, 0);
    DS_FIELD_W(s16, arg0, 0x46, 0);
    DS_FIELD_W(s32, arg0, 0x48, 0);
    DS_FIELD_W(s32, arg0, 0x4C, 0);
    DS_FIELD_W(s32, arg0, 0x50, 0);
    return arg0;
}
