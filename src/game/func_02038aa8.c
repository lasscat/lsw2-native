/* Converted from lsw2-cpp (func_02038aa8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02038aa8(ds_ptr arg0) {
    s32 temp_r1;
    ds_ptr temp_r0;

    DS_FIELD_W(s8, arg0, 0x19, 1);
    temp_r0                     = DS_FIELD_R(ds_ptr, arg0, 0x10);
    temp_r1                     = DS_FIELD_R(s32, temp_r0, 0x194);
    if (temp_r1 & 0x01400000) {
        return;
    }
    if (temp_r1 == 0) {
        return;
    }
    if (DS_FIELD_R(u16, temp_r0, 0xC) != 4) {
        return;
    }
    DS_VCALL(temp_r0, 0x3C, s32(*)(ds_ptr, s32), temp_r0, DS_FIELD_R(s32, arg0, 4));
}
