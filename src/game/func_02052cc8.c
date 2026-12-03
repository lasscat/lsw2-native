/* Converted from lsw2-cpp (func_02052cc8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02052cc8(ds_ptr arg0) {
    s32 temp_r0;

    temp_r0 = func_0205e80c(0xF8, 0, 4);
    if (temp_r0 == 0) {
        return;
    }
    func_0200b174(temp_r0, 0, DS_FIELD_R(u8, arg0, 8), 1, (s32) DS_FIELD_R(u8, arg0, 9), 1, 1);
}
