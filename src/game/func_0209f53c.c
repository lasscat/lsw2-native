/* Converted from lsw2-cpp (func_0209f53c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209f53c (32 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0209f53c(s32 value, u32 index) {
    return func_0209f55c(value, *(u16 *) (DS_ADDR(data_020eb7bc) + index * 8), index);
}
