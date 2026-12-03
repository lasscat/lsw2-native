/* Converted from lsw2-cpp (func_0200631c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0200631c(s32 arg0) {
    s32 var_r4;
    s32 var_r5;

    var_r4 = 0;
    var_r5 = 0;
    do {
        u16 id = DS_FIELD_R(u16, arg0, 0x6e8u + (u32)var_r5 * 2u);
        if (id != 0xFA) {
            var_r4 |= DS_FIELD_R(s32, func_0208dad8(id), 0xC);
        }
        var_r5 += 1;
    } while (var_r5 < 5);
    return var_r4;
}
