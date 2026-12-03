/* Converted from lsw2-cpp (func_0209435c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209435c(ds_ptr arg0, ds_ptr arg1, s16 arg2, s32 arg3) {
    DS_FIELD_W(s32, arg0, 0, (s32) DS_FIELD_R(s32, arg1, 0));
    DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, arg1, 4));
    DS_FIELD_W(s32, arg0, 8, (s32) DS_FIELD_R(s32, arg1, 8));
    DS_FIELD_W(s32, arg0, 0xC, arg3);
    DS_FIELD_W(s16, arg0, 0x10, arg2);
}
