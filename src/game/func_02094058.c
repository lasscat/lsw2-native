/* Converted from lsw2-cpp (func_02094058) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 func_02094058(s32 arg0) {
    ds_ptr va = DS_ADDR(data_020f69c9) + (u32)arg0 * 8u;
    return *DS_PTR(u8, va);
}
