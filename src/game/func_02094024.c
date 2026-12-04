/* Converted from lsw2-cpp (func_02094024) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02094024(s32 arg0) {
    ds_ptr ptr = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff674), (u32)arg0 * 4u);

    return DS_FIELD_R(s32, ptr, 0x18);
}
