/* Converted from lsw2-cpp (func_020b8a90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b8a90(void) {
    s32 temp_r1_2;
    s32 temp_r1_3;
    u8 temp_r1;
    u8 temp_r2;
    u8 temp_r3;

    temp_r3 = DS_FIELD_R(u8, data_0210daf0, 0x38);
    if (temp_r3 == 0) {
        return;
    }
    temp_r2 = DS_FIELD_R(u8, data_0210daf0, 0x37);
    temp_r1 = DS_FIELD_R(u8, data_0210daf0, 0x36);
    if ((u32) temp_r1 > (u32) temp_r2) {
        temp_r1_2 = temp_r1 - temp_r3;
        if (temp_r1_2 > (s32) temp_r2) {
            DS_FIELD_W(u8, data_0210daf0, 0x36, (u8) temp_r1_2);
        } else {
            DS_FIELD_W(u8, data_0210daf0, 0x36, temp_r2);
            DS_FIELD_W(u8, data_0210daf0, 0x38, 0U);
        }
    } else if ((u32) temp_r1 < (u32) temp_r2) {
        temp_r1_3 = temp_r1 + temp_r3;
        if (temp_r1_3 < (s32) temp_r2) {
            DS_FIELD_W(u8, data_0210daf0, 0x36, (u8) temp_r1_3);
        } else {
            DS_FIELD_W(u8, data_0210daf0, 0x36, temp_r2);
            DS_FIELD_W(u8, data_0210daf0, 0x38, 0U);
        }
    } else {
        DS_FIELD_W(u8, data_0210daf0, 0x38, 0U);
    }
    func_020b861c(2);
}
