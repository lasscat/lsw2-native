/* Converted from lsw2-cpp (func_0205e5b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205e5b0(s32 arg0) {
    s32 temp_r4;
    s32 temp_r5;

    temp_r5 = DS_FIELD_R(s32, DS_ADDR(data_02102848),
                         (u32)func_020c2944(arg0) << 5);
    temp_r4 = func_020c293c(arg0);
    NNS_FndFreeToExpHeap(temp_r5, arg0);
    return temp_r4;
}
