/* Converted from lsw2-cpp (func_0206b828) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206b828(ds_ptr arg0, ds_ptr arg1, s16 arg2, s16 arg3, u8 arg4) {
    s32 temp_r4;
    ds_ptr temp_r5;

    temp_r4                         = DS_FIELD_R(s32, arg1, 0);
    temp_r5                         = arg0 + (temp_r4 << 5);
    DS_FIELD_W(s32, temp_r5, 0xC, temp_r4);
    DS_FIELD_W(s32, temp_r5, 0x10, (s32) DS_FIELD_R(s32, arg1, 4));
    DS_FIELD_W(s16, temp_r5, 0x16, arg2);
    DS_FIELD_W(s16, temp_r5, 0x14, arg3);
    DS_FIELD_W(s32, arg0, 0x60, 0);
    if (arg4 != 0) {
        return;
    }
    func_0206b868(arg0, DS_FIELD_R(s32, arg1, 0));
}
