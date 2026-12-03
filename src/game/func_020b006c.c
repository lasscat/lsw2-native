/* Converted from lsw2-cpp (func_020b006c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020b006c(void) {
    u16 var_r6;

    if (DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xA) == 0) {
        return 0;
    }
    var_r6 = 1;
loop_3:
    if ((DS_FIELD_R(u16, DS_ADDR(data_0210da80), 0xA) & (1 << var_r6)) && (MB_CommIsBootable(var_r6) == 0)) {
        return 0;
    }
    var_r6 += 1;
    if ((u32) var_r6 >= 0x10U) {
        return 1;
    }
    goto loop_3;
}
