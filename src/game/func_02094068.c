/* Converted from lsw2-cpp (func_02094068) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_02094068(s32 arg0) {
    ds_ptr va = DS_ADDR(data_020f69ca) + (u32)arg0 * 8u;
    return *DS_PTR(u8, va);
}
