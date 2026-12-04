/* Converted from lsw2-cpp (func_0206640c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0206640c(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3) {
    return arg1 + ((arg3 / 8) * DS_PTR(s32, arg0 + 0x24)[0] + arg2 / 8) * 2;
}
