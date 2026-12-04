/* Converted from lsw2-cpp (func_020bb36c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020bb36c(s32 arg0) {
    return arg0 | (DS_FIELD_R(s32, DS_ADDR(data_0210dc58), (u32)arg0 * 0x1C) << 8);
}
