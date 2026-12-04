/* Converted from lsw2-cpp (func_02093fd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_02093fd0(s32 arg0) {
    return DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff674), (u32)arg0 * 4), 0);
}
