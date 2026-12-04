/* Converted from lsw2-cpp (func_0205e5f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205e5f4(s32 arg0, s32 arg1) {
    ds_ptr block = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102848),
                              (u32)func_020c2944((ds_ptr)arg0) << 5);
    NNS_FndResizeForMBlockExpHeap(block, (ds_ptr)arg0, (u32)arg1);
    return arg0;
}
