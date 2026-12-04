/* Converted from lsw2-cpp (func_020b4564) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b4564(s32 arg0) {
    s32 temp_r1;
    s32 var_r4;

    if (arg0 == 4) {
        var_r4 = 0;
        do {
            func_020b4564(var_r4);
            var_r4 += 1;
        } while (var_r4 < 3);
        return;
    }
    temp_r1 = DS_FIELD_R(s32, DS_ADDR(data_0210dafc), (u32)arg0 << 2);
    if (temp_r1 != 0) {
        DS_GLOBAL(s32, data_0210daf0) = temp_r1;
    }
}
