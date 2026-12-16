/* Converted from lsw2-cpp (func_0208a5b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s8 func_0208a5b4(s32 arg0) {
    s8 var_r5;
    u8 var_r6;

    var_r5 = -1;
    var_r6 = 0;
loop_1:
    if (DS_FIELD_R(s8, ((var_r6 * 0xA) + arg0), 0x28CC) == game_world_get_level_id(DS_ADDR(data_0210930c))) {
        var_r5 = var_r6;
    } else {
        var_r6 = (u8) (var_r6 + 1);
        if ((u32) var_r6 < 7U) {
            goto loop_1;
        }
    }
    return var_r5;
}
