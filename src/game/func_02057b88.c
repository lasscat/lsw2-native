/* Converted from lsw2-cpp (func_02057b88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02057b88 (44 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_02057b88(s32 arg0, ds_ptr arg1_va) {
    u32 *arg1 = (arg1_va != 0u) ? DS_PTR(u32, arg1_va) : NULL;
    u32 temp_r0;
    ds_ptr p;

    temp_r0 = *arg1 << 0xC;
    p = game_camera_get();
    DS_FIELD_W(u32, p, 0x364, temp_r0);
    return (s32)p;
}
