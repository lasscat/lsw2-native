/* Converted from lsw2-cpp (func_020583d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020583d0(s32 arg0, ds_ptr arg1) {
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    DS_FIELD_W(s16, temp_r0, 0x6B6, 0);
    func_02004b78(temp_r0, 5);
}
