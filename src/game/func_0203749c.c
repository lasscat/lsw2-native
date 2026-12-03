/* Converted from lsw2-cpp (func_0203749c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203749c(ds_ptr arg0, s32 arg1, s8 arg2) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe024));
    DS_FIELD_W(s16, arg0, 0xE, 0);
    DS_FIELD_W(s16, arg0, 0x10, 0);
    DS_FIELD_W(s8, arg0, 0x12, arg2);
    DS_FIELD_W(s32, arg0, 0x14, 0);
}
