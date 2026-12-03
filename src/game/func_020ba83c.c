/* Converted from lsw2-cpp (func_020ba83c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ba83c(s32 arg0) {
    if (func_020bb918(arg0) == 0) {
        return 0;
    }
    return ((u8) arg0 * 0x1C) + DS_ADDR(data_0210dc48);
}
