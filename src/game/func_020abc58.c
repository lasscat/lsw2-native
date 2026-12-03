/* Converted from lsw2-cpp (func_020abc58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020abc58 (68 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_020abc58(ds_ptr arg0, s32 arg1) {
    void *temp_r2;
    void *var_r3;

    var_r3 = DS_FIELD_R(ds_ptr, arg0, 4);
    while (var_r3 != NULL) {
        temp_r2 = DS_FIELD_R(ds_ptr, var_r3, 0);
        if (arg1 == DS_FIELD_R(u16, temp_r2, 0x10)) {
            return func_020abda4(DS_FIELD_R(s32, temp_r2, 8), 1);
        }
        var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
    }
    return 0;
}
