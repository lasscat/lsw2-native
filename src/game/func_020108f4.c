/* Converted from lsw2-cpp (func_020108f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020108f4(ds_ptr arg0, s32 arg1, s32 arg2) {
    void *temp_r3;
    s32 temp_r4;

    DS_FIELD_W(u8, arg0, 0x1b2, arg2);
    DS_FIELD_W(u8, arg0, 0x1b1, arg1);
    DS_FIELD_W(u8, arg0, 0x1b0, DS_FIELD_R(u8, arg0, 0x1b1));
    DS_FIELD_W(s8, arg0, 0x1af, -1);
    if (DS_FIELD_R(u8, arg0, 0x1ae) == 0) {
        DS_FIELD_W(s8, arg0, 0x1af, 1);
    }
    DS_FIELD_R(u16, arg0, 0x1a8) |= 0x20;
    temp_r3 = DS_FIELD_R(ds_ptr, arg0, 0xdc);
    temp_r4 = DS_FIELD_R(s32, (u8 *) temp_r3 + DS_FIELD_R(u16, temp_r3, 0xe), 0xc);
    func_020c6240((u8 *) temp_r3 + temp_r4, 0, 0x1f0000);
}
