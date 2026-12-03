/* Converted from lsw2-cpp (func_02046530) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02046530(ds_ptr arg0, s32 arg1, s8 arg2, s8 arg3) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdbc4));
    DS_FIELD_W(s32, arg0, 4, arg1);
    DS_FIELD_W(s8, arg0, 0xC, 0);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe318));
    DS_FIELD_W(s8, arg0, 0xE, arg2);
    DS_FIELD_W(s8, arg0, 0x16, 0x1F);
    DS_FIELD_W(s8, arg0, 0x1A, 0);
    DS_FIELD_W(s8, arg0, 0x1B, 0);
    DS_FIELD_W(s8, arg0, 0x1C, arg3);
    DS_FIELD_W(s32, arg0, 0x20, 0);
}
