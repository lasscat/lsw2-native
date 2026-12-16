/* Converted from lsw2-cpp (func_0205e540) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205e540 (32 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr game_heap_alloc(u32 size, u32 heap_index, s32 alignment) {
    ds_ptr result = func_0205e560(heap_index, size, alignment);
    if (result == 0u) {
        result = 0u;
    }
    return result;
}
