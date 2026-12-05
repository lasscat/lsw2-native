/* Converted from lsw2-cpp (func_0205bcbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205bcbc(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r3_2;
    ds_ptr temp_r2;
    ds_ptr temp_r3;

    temp_r2 = DS_FIELD_R(ds_ptr, arg0, 4);
    if (DS_FIELD_R(ds_ptr, arg1, 0) == arg0) {
        DS_FIELD_W(ds_ptr, arg1, 0, temp_r2);
    }
    DS_FIELD_W(ds_ptr, arg0, 4, DS_FIELD_R(ds_ptr, temp_r2, 0));
    temp_r3 = DS_FIELD_R(ds_ptr, temp_r2, 0);
    if (temp_r3 != 0) {
        DS_FIELD_W(s32, temp_r3, 8, (s32) ((s32) arg0 | (DS_FIELD_R(s32, temp_r3, 8) & 1)));
    }
    DS_FIELD_W(s32, temp_r2, 8, (s32) ((DS_FIELD_R(s32, arg0, 8) & ~1) | (DS_FIELD_R(s32, temp_r2, 8) & 1)));
    temp_r3_2 = (ds_ptr) (DS_FIELD_R(s32, arg0, 8) & ~1);
    if (arg0 == DS_FIELD_R(ds_ptr, temp_r3_2, 0)) {
        DS_FIELD_W(ds_ptr, temp_r3_2, 0, temp_r2);
    } else {
        DS_FIELD_W(ds_ptr, temp_r3_2, 4, temp_r2);
    }
    DS_FIELD_W(ds_ptr, temp_r2, 0, arg0);
    DS_FIELD_W(s32, arg0, 8, (s32) ((s32) temp_r2 | (DS_FIELD_R(s32, arg0, 8) & 1)));
}
