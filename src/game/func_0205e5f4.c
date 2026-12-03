/* Converted from lsw2-cpp (func_0205e5f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205e5f4(s32 arg0, s32 arg1) {
    NNS_FndResizeForMBlockExpHeap(*((s32 *) (DS_ADDR(data_02102848) + (func_020c2944() << 5))), arg0, arg1);
    return arg0;
}
