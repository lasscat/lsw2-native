/* Converted from lsw2-cpp (func_0201db88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201db88(ds_ptr arg0, ds_ptr arg1, s32 arg2, s32 arg3) {
    s8 temp_r1;
    u8 temp_r2;

    temp_r2 = DS_FIELD_R(u8, DS_ADDR(data_020f0214), (u32)arg3 << 1);
    if ((s32) temp_r2 <= 0) {
        return;
    }
    if ((DS_FIELD_R(u16, arg1, 0xC) == 0x10) && (DS_FIELD_R(u8, arg0, 0x216) == 0)) {
        temp_r1 = DS_FIELD_R(s8, arg0, 0x1C1);
        if ((s32) temp_r1 > 0) {
            DS_FIELD_W(s8, arg0, 0x1C1, (s8) (temp_r1 - temp_r2));
        }
        if ((s32) DS_FIELD_R(s8, arg0, 0x1C1) <= 0) {
            DS_FIELD_W(s8, arg0, 0x1BC, 1);
        }
    }
}
