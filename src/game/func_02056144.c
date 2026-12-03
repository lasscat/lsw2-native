/* Converted from lsw2-cpp (func_02056144) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056144(s32 arg0, ds_ptr arg1) {
    s32 temp_r1;
    s32 temp_r4;

    temp_r4 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    temp_r1 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 2), DS_FIELD_R(u8, arg1, 3));
    if ((temp_r4 != 0) && (temp_r1 != 0)) {
        func_02018200(temp_r4, temp_r1, 0);
    }
}
