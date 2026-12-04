/* Converted from lsw2-cpp (func_02094038) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02094038(s32 arg0) {
    ds_ptr va = DS_ADDR(data_020f69c4) + ((u32)arg0 << 3);
    return *DS_PTR(s32, va);
}
