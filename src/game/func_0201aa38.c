/* Converted from lsw2-cpp (func_0201aa38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201aa38(ds_ptr arg0) {
    s32 temp_r2;

    DS_FIELD_W(u16, arg0, 0x3E, (u16) (DS_FIELD_R(u16, arg0, 0x3E) - 1));
    DS_FIELD_W(s32, arg0, 0x2C, (s32) (DS_FIELD_R(s32, arg0, 0x2C) + DS_FIELD_R(s32, arg0, 0x34)));
    temp_r2                      = DS_FIELD_R(s32, arg0, 0x30) + DS_FIELD_R(s32, arg0, 0x38);
    DS_FIELD_W(s32, arg0, 0x30, temp_r2);
    func_0201a934(arg0, DS_FIELD_R(s32, arg0, 0x2C), temp_r2, DS_FIELD_R(s16, arg0, 0x3C));
}
