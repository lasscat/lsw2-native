/* Converted from lsw2-cpp (func_0204c654) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204c654(ds_ptr arg0, ds_ptr arg1) {
    DS_FIELD_W(s32, arg0, 0, (s32) (DS_FIELD_R(s32, arg1, 0x24) - DS_FIELD_R(s32, arg1, 0x30)));
    DS_FIELD_W(s32, arg0, 4, (s32) (DS_FIELD_R(s32, arg1, 0x24) + DS_FIELD_R(s32, arg1, 0x30)));
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg1, 0x28) - DS_FIELD_R(s32, arg1, 0x34)));
    DS_FIELD_W(s32, arg0, 0xC, (s32) (DS_FIELD_R(s32, arg1, 0x28) + DS_FIELD_R(s32, arg1, 0x34)));
    DS_FIELD_W(s32, arg0, 0x10, (s32) (DS_FIELD_R(s32, arg1, 0x2C) - DS_FIELD_R(s32, arg1, 0x38)));
    DS_FIELD_W(s32, arg0, 0x14, (s32) (DS_FIELD_R(s32, arg1, 0x2C) + DS_FIELD_R(s32, arg1, 0x38)));
}
