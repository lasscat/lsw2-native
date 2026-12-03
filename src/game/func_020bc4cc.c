/* Converted from lsw2-cpp (func_020bc4cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020bc4cc (100 bytes).
 * Names and types are inferred from the binary.
 */

void func_020bc4cc(ds_ptr arg0, s32 var_r6) {
    s32 var_r5;

    if (DS_FIELD_R(ds_ptr, arg0, 0x48) == NULL) {
        return;
    }
    if (var_r6-- == 0) {
        return;
    }
    do {
        var_r5 = 0;
        if ((s32) DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x48), 4) > 0) {
            do {
                func_020bca64(arg0);
                var_r5 += 1;
            } while (var_r5 < (s32) DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 0x48), 4));
        }
    } while (var_r6-- != 0);
}
