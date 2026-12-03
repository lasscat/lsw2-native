/* Converted from lsw2-cpp (func_02096374) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02096374(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r8;
    s32 temp_r4;
    s32 temp_r0;
    s32 x;

    if (arg1 != &DS_FIELD_R(s32, arg0, 4)) {
        arg1[0] = DS_FIELD_R(s32, arg0, 4);
        arg1[1] = DS_FIELD_R(s32, arg0, 8);
        arg1[2] = DS_FIELD_R(s32, arg0, 0xC);
    }
    x = DS_FIELD_R(s32, arg0, 0x10) >> 12;
    func_02007f24(&temp_r8, 0.01 * (double) func_02062a7c(-x * 50, x * 50));
    arg1[0] += temp_r8;
    x = DS_FIELD_R(s32, arg0, 0x18) >> 12;
    func_02007f24(&temp_r4, 0.01 * (double) func_02062a7c(-x * 50, x * 50));
    arg1[2] += temp_r4;
    if (DS_FIELD_R(u8, arg0, 0x1F) == 0) {
        x = DS_FIELD_R(s32, arg0, 0x14) >> 12;
        func_02007f24(&temp_r0, 0.01 * (double) func_02062a7c(-x * 50, x * 50));
        arg1[1] += temp_r0;
    }
}
