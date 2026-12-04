/* Converted from lsw2-cpp (func_020536ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020536ec(s32 arg0, ds_ptr arg1) {
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r0_3;

    temp_r0 = func_020531d8((ds_ptr) arg0);
    DS_FIELD_W(s32, temp_r0, 8, DS_FIELD_R(s32, arg1, 0));
    DS_FIELD_W(s32, temp_r0, 0xC, DS_FIELD_R(s32, arg1, 4));
    if ((func_020539c8((ds_ptr) arg0) != 0) || (func_02053964((ds_ptr) arg0) != 0)) {
        temp_r0_2 = func_020531d8((ds_ptr) arg0);
        DS_FIELD_W(u32, temp_r0_2, 4, DS_FIELD_R(u32, temp_r0_2, 4) | 1u);
        return;
    }
    temp_r0_3 = func_020531d8((ds_ptr) arg0);
    DS_FIELD_W(u32, temp_r0_3, 4, DS_FIELD_R(u32, temp_r0_3, 4) | 2u);
}
