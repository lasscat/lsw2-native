/* Converted from lsw2-cpp (func_0204c864) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204c864 (40 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_0204c864(ds_ptr object_va) {
    u16 *object = (object_va != 0u) ? DS_PTR(u16, object_va) : NULL;
    u32 value = *object;
    if (value != 0xffff) {
        func_0205ab6c(value);
    }
    return object_va;
}
