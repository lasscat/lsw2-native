/* Converted from lsw2-cpp (func_0204c74c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204c74c(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    DS_FIELD_W(s32, arg2, 0, (s32) (DS_FIELD_R(s32, arg0, 0) + DS_FIELD_R(s32, arg1, 0)));
    DS_FIELD_W(s32, arg2, 4, (s32) (DS_FIELD_R(s32, arg0, 4) + DS_FIELD_R(s32, arg1, 0)));
    DS_FIELD_W(s32, arg2, 8, (s32) (DS_FIELD_R(s32, arg0, 8) + DS_FIELD_R(s32, arg1, 4)));
    DS_FIELD_W(s32, arg2, 0xC, (s32) (DS_FIELD_R(s32, arg0, 0xC) + DS_FIELD_R(s32, arg1, 4)));
    DS_FIELD_W(s32, arg2, 0x10, (s32) (DS_FIELD_R(s32, arg0, 0x10) + DS_FIELD_R(s32, arg1, 8)));
    DS_FIELD_W(s32, arg2, 0x14, (s32) (DS_FIELD_R(s32, arg0, 0x14) + DS_FIELD_R(s32, arg1, 8)));
}
