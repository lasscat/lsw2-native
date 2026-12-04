/* Converted from lsw2-cpp (func_02059988) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059988(s32 arg0, ds_ptr arg1) {
    s32 temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == 0) {
        return;
    }
    func_02026318(temp_r0);
}
