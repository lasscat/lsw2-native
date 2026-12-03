/* Converted from lsw2-cpp (func_02093fbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_02093fbc(s32 arg0) {
    return DS_FIELD_R(u16, *((s32 *) (DS_ADDR(data_020ff674) + (arg0 * 4))), 0x10);
}
