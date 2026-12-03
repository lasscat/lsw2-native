/* Converted from lsw2-cpp (func_020749b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020749b0(s32 arg0, ds_ptr arg1, s32 arg2, s32 arg3) {
    DS_FIELD_W(s32, arg1, 8, (s32) (DS_FIELD_R(s32, arg1, 8) + (func_02062a7c(arg2, arg3) << 0xC)));
}
