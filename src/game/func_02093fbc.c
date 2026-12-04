/* Converted from lsw2-cpp (func_02093fbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u16 func_02093fbc(s32 arg0) {
    ds_ptr entry = (ds_ptr)DS_FIELD_R(u32, DS_ADDR(data_020ff674), (u32)arg0 * 4u);
    return DS_FIELD_R(u16, entry, 0x10);
}
