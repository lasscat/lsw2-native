/* Converted from lsw2-cpp (func_0209678c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209678c(s32 arg0, ds_ptr arg1) {
    DS_FIELD_W(s32, arg1, 0x28, (s32) (DS_FIELD_R(s32, arg1, 0x28) | 1));
}
