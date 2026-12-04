/* Converted from lsw2-cpp (func_0201f58c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201f58c(s32 arg0, s8 arg1) {
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;

    temp_r0 = (ds_ptr) func_02017800(arg0, 0);
    if (temp_r0 != 0u) {
        DS_FIELD_W(s8, temp_r0, 0x216, arg1);
        func_020261fc(temp_r0);
    }
    temp_r0_2 = (ds_ptr) func_02017800(arg0, 1);
    if (temp_r0_2 == 0u) {
        return;
    }
    DS_FIELD_W(s8, temp_r0_2, 0x216, arg1);
    func_020261fc(temp_r0_2);
}
