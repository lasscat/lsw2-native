/* Converted from lsw2-cpp (func_0208c7e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0208c7e8(s32 arg0) {
    u32 var_r4;

    var_r4 = 0;
loop_1:
    if (func_0208c77c(arg0, var_r4) == 0) {
        return 0;
    }
    var_r4 += 1;
    if (var_r4 >= 0x10U) {
        return 1;
    }
    goto loop_1;
}
