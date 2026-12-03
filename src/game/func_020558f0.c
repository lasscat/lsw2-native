/* Converted from lsw2-cpp (func_020558f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020558f0(s32 arg0, ds_ptr arg1, ds_ptr arg2) {
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_3;
    void *temp_r1;

    temp_r0                        = func_0205e018();
    DS_FIELD_W(ds_ptr, temp_r0, 0, arg1);
    DS_FIELD_W(ds_ptr, temp_r0, 4, (void *) *arg2);
    DS_FIELD_W(s32, temp_r0, 8, (s32) ((s32) arg2 | 0x80000000));
    temp_r0_2                      = *arg2;
    if (temp_r0_2 != NULL) {
        DS_FIELD_W(ds_ptr, temp_r0_2, 8, temp_r0);
    }
    *arg2                            = temp_r0;
    temp_r0_3                        = func_0205e018(arg0);
    DS_FIELD_W(ds_ptr, temp_r0_3, 0, temp_r0);
    DS_FIELD_W(ds_ptr, temp_r0_3, 4, (void *) DS_FIELD_R(ds_ptr, arg1, 0x28));
    temp_r1                          = DS_FIELD_R(ds_ptr, arg1, 0x28);
    if (temp_r1 != NULL) {
        DS_FIELD_W(ds_ptr, temp_r1, 8, temp_r0_3);
    }
    DS_FIELD_W(ds_ptr, arg1, 0x28, temp_r0_3);
}
