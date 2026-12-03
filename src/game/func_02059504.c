/* Converted from lsw2-cpp (func_02059504) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059504(s32 arg0, ds_ptr arg1) {
    s32 temp_r0;
    u8 temp_r2;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 2), DS_FIELD_R(u8, arg1, 3));
    if (temp_r0 == 0) {
        return;
    }
    temp_r2 = DS_FIELD_R(u8, arg1, 4);
    func_0200c724(temp_r0, DS_FIELD_R(u16, arg1, 0), temp_r2, (s8) temp_r2);
}
