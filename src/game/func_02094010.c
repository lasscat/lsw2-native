/* Converted from lsw2-cpp (func_02094010) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_02094010(s32 arg0) {
    ds_ptr entry = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff674), (u32) arg0 * 4);

    return DS_FIELD_R(u16, entry, 0xE);
}
