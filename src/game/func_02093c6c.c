/* Converted from lsw2-cpp (func_02093c6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02093c6c (48 bytes).
 * Names and types are inferred from the binary.
 */
void func_02093c6c(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        DS_GLOBAL(s32, data_027e02a8) |= 3;
    } else {
        DS_GLOBAL(s32, data_027e02a8) &= ~3;
    }
}
