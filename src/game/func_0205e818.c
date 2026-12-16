/* Converted from lsw2-cpp (func_0205e818) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205e818(u32 size, u32 heap_index, s32 alignment) {
    return game_heap_alloc(size, heap_index, alignment);
}
