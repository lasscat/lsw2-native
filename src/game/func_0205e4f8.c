/* Converted from lsw2-cpp (func_0205e4f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205e4f8(u32 size, u32 heap_index, s32 alignment) {
    ds_ptr allocation = game_heap_alloc(size, heap_index, alignment);
    if (allocation != 0u) {
        u32 divisor = (u32)alignment;
        u32 expanded = size + divisor - 1u;
        MIi_CpuClear32(0, allocation, expanded - expanded % divisor);
    }
    return allocation;
}
