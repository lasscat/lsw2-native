/* Converted from lsw2-cpp (func_0201c828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_0201c828(s32 arg0) {
    u32 var_r2;
    u32 var_r3;
    s32 var_ip;
    u16 temp_r1;

    var_r2 = 0;
    var_r3 = 0;
    var_ip = 0;
    do {
        temp_r1 = DS_FIELD_R(u16, (arg0 + (var_r3 * 2)), 2);
        var_r3 += 1;
        var_r2 += temp_r1 << var_ip;
        var_ip += 8;
    } while (var_r3 < 4U);
    return var_r2;
}
