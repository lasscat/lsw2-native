/* Converted from lsw2-cpp (func_020608fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020608fc(ds_ptr arg0) {
    return ((s32) DS_FIELD_R(u16, arg0, 2) >> 9) & 0x1F;
}
