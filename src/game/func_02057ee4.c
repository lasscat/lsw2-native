/* Converted from lsw2-cpp (func_02057ee4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057ee4(s32 arg0, ds_ptr arg1) {
    volatile s32 sp14;
    s32 temp_r0;
    u8 temp_r0_2;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == 0) {
        return;
    }
    temp_r0_2 = DS_FIELD_R(u8, arg1, 9);
    if (temp_r0_2 == 0) {
        sp14 = -0x1000;
    } else {
        sp14 = FX_Div(temp_r0_2 << 0xC, 0xA000);
    }
    func_0202da2c(temp_r0, DS_FIELD_R(u8, arg1, 2), DS_FIELD_R(u8, arg1, 3), DS_FIELD_R(u8, arg1, 4),
                  (s32) DS_FIELD_R(u8, arg1, 5), (s32) DS_FIELD_R(u8, arg1, 6), (s32) DS_FIELD_R(u8, arg1, 7),
                  (s32) DS_FIELD_R(u8, arg1, 8), sp14);
}
