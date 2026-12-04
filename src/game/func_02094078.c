/* Converted from lsw2-cpp (func_02094078) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_02094078(s32 arg0) {
    return DS_FIELD_R(u8, DS_ADDR(data_020f69cb), (u32)arg0 * 8u);
}
