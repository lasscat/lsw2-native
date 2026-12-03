/* Converted from lsw2-cpp (func_02059b2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059b2c(s32 arg0, ds_ptr arg1) {
    s32 sp[3];
    s32 a;
    s32 b;
    s32 c;
    s32 temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 6), DS_FIELD_R(u8, arg1, 7));
    if (temp_r0 == 0) {
        return;
    }
    a     = DS_FIELD_R(s16, arg1, 4) << 0xC;
    b     = DS_FIELD_R(s16, arg1, 2) << 0xC;
    c     = DS_FIELD_R(s16, arg1, 0) << 0xC;
    sp[0] = c;
    sp[1] = b;
    sp[2] = a;
    func_02094bf0(DS_ADDR(data_021093b0), temp_r0 + 0xB0, sp, DS_FIELD_R(u8, arg1, 8));
}
