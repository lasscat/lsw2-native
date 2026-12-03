/* Converted from lsw2-cpp (func_020b9c4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b9c4c(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(s32, arg0, 0x50, (s32) ((arg1 * 0xC) + DS_ADDR(data_020f861c)));
}
