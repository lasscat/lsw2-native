/* Converted from lsw2-cpp (func_020554cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020554cc(s32 arg0, ds_ptr arg1, ds_ptr arg2) {
    ds_ptr temp_r0;
    ds_ptr temp_r0_2;
    ds_ptr temp_r0_3;
    ds_ptr temp_r1;

    temp_r0 = func_0205e018((ds_ptr) arg0);
    DS_FIELD_W(ds_ptr, temp_r0, 0, arg1);
    DS_FIELD_W(ds_ptr, temp_r0, 4, DS_FIELD_R(ds_ptr, arg2, 0));
    DS_FIELD_W(u32, temp_r0, 8, arg2 | 0x80000000u);
    temp_r0_2 = DS_FIELD_R(ds_ptr, arg2, 0);
    if (temp_r0_2 != 0u) {
        DS_FIELD_W(ds_ptr, temp_r0_2, 8, temp_r0);
    }
    DS_FIELD_W(ds_ptr, arg2, 0, temp_r0);
    temp_r0_3 = func_0205e018((ds_ptr) arg0);
    DS_FIELD_W(ds_ptr, temp_r0_3, 0, temp_r0);
    DS_FIELD_W(ds_ptr, temp_r0_3, 4, DS_FIELD_R(ds_ptr, arg1, 0x5C));
    temp_r1 = DS_FIELD_R(ds_ptr, arg1, 0x5C);
    if (temp_r1 != 0u) {
        DS_FIELD_W(ds_ptr, temp_r1, 8, temp_r0_3);
    }
    DS_FIELD_W(ds_ptr, arg1, 0x5C, temp_r0_3);
}
