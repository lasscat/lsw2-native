/* Converted from lsw2-cpp (func_020601f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020601f4(s32 arg0, s32 arg1, s32 arg2) {
    *DS_PTR(s32, DS_ADDR(data_021029e0) + ((u32) arg2 << 5)) = arg1;
}
