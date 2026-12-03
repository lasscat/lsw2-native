/* Converted from lsw2-cpp (func_02095f90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02095f90 (24 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02095f90(ds_ptr arg0_va, s32 arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    u8 *p = (u8 *) *arg0;
    return (u8 *) arg0 + 4 + (p[arg1] * 3);
}
