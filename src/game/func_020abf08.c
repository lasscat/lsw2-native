/* Converted from lsw2-cpp (func_020abf08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020abf08 (68 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_020abf08(ds_ptr arg0, s32 arg1) {
    void *var_r4;
    s32 temp_r5;

    var_r4 = DS_FIELD_R(ds_ptr, arg0, 4);
    while (var_r4 != NULL) {
        temp_r5 = DS_FIELD_R(s32, var_r4, 0);
        if (func_020abd64(temp_r5, arg1) != 0) {
            return temp_r5;
        }
        var_r4 = DS_FIELD_R(ds_ptr, var_r4, 4);
    }
    return 0;
}
