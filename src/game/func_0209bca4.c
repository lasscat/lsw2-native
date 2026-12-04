/* Converted from lsw2-cpp (func_0209bca4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209bca4 (24 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209bca4(s32 arg0, s32 arg1) {
    ds_ptr base = (u32)arg0 + 0x1C;
    ds_ptr off  = (u32)arg1 << 1;

    *DS_PTR(s16, base + off) += 1;
}
