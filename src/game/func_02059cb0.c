/* Converted from lsw2-cpp (func_02059cb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059cb0(s32 arg0, ds_ptr arg1) {
    s32 var_r2;
    ds_ptr temp_r0;

    temp_r0 = (ds_ptr)func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == 0) {
        return;
    }
    if (!(DS_FIELD_R(s32, temp_r0, 8) & 0x100000)) {
        return;
    }
    var_r2 = 0;
    if ((DS_FIELD_R(u8, arg1, 3) == 0) && (DS_FIELD_R(s32, temp_r0, 0x1B8) & 0x300)) {
        var_r2 = 2;
    }
    DS_FIELD_W(u8, temp_r0, 0x1AE, (u8) DS_FIELD_R(u8, arg1, 2));
    func_020108f4(temp_r0, 1, var_r2);
}
