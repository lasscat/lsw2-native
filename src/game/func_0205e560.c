/* Converted from lsw2-cpp (func_0205e560) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205e560(u32 heap_index, u32 size, s32 alignment) {
    ds_ptr heap = DS_FIELD_R(ds_ptr, DS_ADDR(data_02102848), heap_index << 5);
    func_020c292c(heap, (u16)heap_index);
    if (DS_GLOBAL(s32, data_027e02a4) != 0) {
        alignment = (s32)(0u - (u32)alignment);
    }
    return NNS_FndAllocFromExpHeapEx(heap, size, alignment);
}
