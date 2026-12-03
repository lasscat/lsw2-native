/* Converted from lsw2-cpp (func_02036970) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02036970 (96 bytes).
 * Names and types are inferred from the binary.
 */

void func_02036970(ds_ptr arg0) {
    s32 var_r1;
    s32 var_r1_2;
    s32 var_r2;

    var_r1 = DS_FIELD_R(s32, arg0, 0x10);
    if (var_r1 != 0) {
        var_r1 -= 4;
    }
    if (var_r1 != 0) {
        var_r2   = DS_FIELD_R(s32, arg0, 0x18);
        var_r1_2 = var_r2;
        if (var_r2 != 0) {
            var_r1_2 = var_r2 - 4;
        }
        if (var_r1_2 != 0) {
            if (var_r2 != 0) {
                var_r2 -= 4;
            }
            func_02029664(DS_FIELD_R(s32, arg0, 4) + 0x608, var_r2 + 0xB0);
            return;
        }
    }
    DS_FIELD_W(u8, arg0, 0xC, (u8) (DS_FIELD_R(u8, arg0, 0xC) | 1));
}
