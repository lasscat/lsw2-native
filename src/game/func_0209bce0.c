/* Converted from lsw2-cpp (func_0209bce0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209bce0 (24 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209bce0(s32 arg0, s32 arg1, s32 arg2) {
    ds_ptr addr = (u32)arg0 + 0x14u + (u32)arg1 * 2u;
    *DS_PTR(s16, addr) += arg2;
}
