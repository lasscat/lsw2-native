/* Converted from lsw2-cpp (func_02055abc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055abc(void) {
    s32 var_r4;
    s32 var_r5;
    ds_ptr var_r6;
    s32 var_r7;
    var_r5 = 0x05000000;
    var_r6 = DS_ADDR(data_02101efc);
    var_r7 = var_r5 + 0x200;
    var_r4 = 0;
    do {
        DS_FIELD_W(s32, var_r6, 0x200, var_r5);
        DS_FIELD_W(s32, var_r6, 0x404, var_r7);
        func_02055c48(var_r4);
        var_r5 += 0x400;
        var_r6 = var_r6 + 0x408u;
        var_r4 += 1;
        var_r7 += 0x400;
    } while (var_r4 < 2);
}
