/* Converted from lsw2-cpp (func_02093fe4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02093fe4(s32 arg0, s32 arg1) {
    return DS_FIELD_R(s32, *((s32 *) (DS_ADDR(data_020ff674) + (arg0 * 4))), 0x14) + (arg1 * 8);
}
