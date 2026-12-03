/* Converted from lsw2-cpp (func_02003998) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02003998(ds_ptr arg0, s8 arg1) {
    s8 var_r1;

    var_r1 = arg1;
    if (var_r1 == 0xC) {
        var_r1 = 0xA;
    }
    DS_FIELD_W(s8, arg0, 0x6F4, var_r1);
}
