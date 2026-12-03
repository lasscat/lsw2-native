/* Converted from lsw2-cpp (func_02058fd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02058fd0(s32 arg0, ds_ptr arg1) {
    s32 temp_r0;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r1;

    temp_r5 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    temp_r4 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 2), DS_FIELD_R(u8, arg1, 3));
    if ((temp_r5 != 0) && (temp_r4 != 0)) {
        temp_r0 = func_0205e80c(0x70, 1, 4);
        var_r1  = temp_r0;
        if (var_r1 != 0) {
            var_r1 = func_02038af0(temp_r0, temp_r5, temp_r4, DS_FIELD_R(u8, arg1, 4));
        }
        func_0202c1a8(temp_r5 + 0x5E0, var_r1);
    }
}
