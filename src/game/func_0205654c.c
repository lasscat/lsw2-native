/* Converted from lsw2-cpp (func_0205654c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205654c(s32 arg0, ds_ptr arg1) {
    s32 var_r1;
    s32 temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == 0) {
        return;
    }
    if (DS_FIELD_R(u8, arg1, 2) != 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    func_0200b7f4(temp_r0, var_r1);
}
