/* Converted from lsw2-cpp (func_02086330) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02086330(s32 arg0) {
    u8 var_r7;
    u8 *p;
    var_r7 = 0;
    do {
        p = DS_ADDR(data_020eedac) + (var_r7 * 0x14);
        if ((*p == 0) && (p[1] == 1)) {
            func_02086458(arg0, var_r7);
        } else if ((*p == 0) && (p[1] == 0)) {
            func_02086558(arg0, var_r7);
        }
        var_r7 += 1;
    } while ((u32) var_r7 < 0x64U);
}
