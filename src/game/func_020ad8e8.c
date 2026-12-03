/* Converted from lsw2-cpp (func_020ad8e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020ad8e8 (48 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_020ad8e8(void) {
    s32 var_r0;
    s32 var_r2;
    ds_ptr var_r3;
    var_r0 = 0;
    var_r2 = 0;
    var_r3 = DS_ADDR(data_0210bf40);
    do {
        var_r2 += 1;
        if (DS_FIELD_R(s32, var_r3, 0xC0) != 0) {
            var_r0 += 1;
        }
        var_r3 += 0xC4;
    } while (var_r2 < 0x10);
    return var_r0;
}
