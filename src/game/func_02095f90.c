/* Converted from lsw2-cpp (func_02095f90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02095f90 (24 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02095f90(ds_ptr arg0_va, s32 arg1) {
    ds_ptr p = DS_FIELD_R(ds_ptr, arg0_va, 0);
    u8 b = DS_FIELD_R(u8, p, arg1);
    return (u32)arg0_va + 4u + (u32)b * 3u;
}
