/* Converted from lsw2-cpp (func_02093690) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02093690 (112 bytes).
 * Names and types are inferred from the binary.
 */

void func_02093690(ds_ptr arg0, ds_ptr arg1) {
    s32 var_r5;
    ds_ptr temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x68);
    if ((temp_r0 != 0) && (DS_FIELD_R(s32, temp_r0, 0x384) != 0)) {
        var_r5 = 0;
        func_02010af0(arg1);
        func_02055128(arg0 + 0x1A0, arg1);
        while ((DS_FIELD_R(u8, arg1, 0x40) == 0) && ((var_r5 += 1) < 0xA)) {
            DS_FIELD_W(s32, arg1, 0x64, -0x5000);
            game_physics_step_actor(arg0, arg1);
        }
    }
}
