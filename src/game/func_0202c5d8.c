/* Converted from lsw2-cpp (func_0202c5d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202c5d8 (96 bytes).
 * Names and types are inferred from the binary.
 */

ds_ptr func_0202c5d8(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r0;
    ds_ptr temp_r5;
    ds_ptr var_r6;

    var_r6 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (var_r6 != 0) {
        var_r6 -= 4;
    }
    temp_r5 = var_r6;
    while (var_r6 != 0) {
        temp_r0 = func_0202c710((s32)arg0, (s32)temp_r5, var_r6, 0);
        if (DS_FIELD_R(s32, var_r6, 4) == arg1) {
            return var_r6;
        }
        var_r6 = temp_r0;
    }
    return 0;
}
