/* Converted from lsw2-cpp (func_02057b48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02057b48 (44 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_02057b48(s32 arg0, ds_ptr arg1_va) {
    s32 *arg1 = (arg1_va != 0u) ? DS_PTR(s32, arg1_va) : NULL;
    volatile s32 sp0;
    volatile s32 sp4;
    ds_ptr p;
    s32 temp_r0;

    temp_r0                    = *arg1 << 0xC;
    sp4                        = temp_r0;
    sp0                        = temp_r0;
    (void)sp0;
    p                          = game_camera_get();
    DS_FIELD_W(s32, p, 0x28C, sp4);
    return (s32) p;
}
