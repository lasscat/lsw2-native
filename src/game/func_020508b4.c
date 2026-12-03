/* Converted from lsw2-cpp (func_020508b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020508b4 (68 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_020508b4(ds_ptr arg0) {
    s32 var_r2;
    u8 temp_r1;

    temp_r1 = DS_FIELD_R(u8, arg0, 0);
    if (!((temp_r1 != 0xFF) && (DS_FIELD_R(u8, arg0, 1) != 0))) {
        var_r2 = 0;
    } else {
        var_r2 = 1;
    }
    if (var_r2 == 0) {
        return 0;
    }
    return func_02067080(DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x38C), temp_r1, DS_FIELD_R(u8, arg0, 1));
}
