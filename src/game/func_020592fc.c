/* Converted from lsw2-cpp (func_020592fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020592fc(s32 arg0, ds_ptr arg1) {
    s32 temp_r0_2;
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 != NULL) {
        temp_r0_2 = DS_FIELD_R(s32, temp_r0, 0x5F8);
        if (temp_r0_2 != 0) {
            func_02035c2c(temp_r0_2, DS_FIELD_R(u8, arg1, 2), 0, 1);
        }
    }
}
