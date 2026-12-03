/* Converted from lsw2-cpp (func_02067800) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067800(ds_ptr arg0) {
    u32 var_r4;

    var_r4 = 1;
    if ((u32) DS_FIELD_R(u8, arg0, 5) < 1U) {
        return;
    }
    do {
        func_02067838(arg0, var_r4);
        var_r4 += 1;
    } while (var_r4 <= (u32) DS_FIELD_R(u8, arg0, 5));
}
