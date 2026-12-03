/* Converted from lsw2-cpp (func_02029398) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02029398(ds_ptr arg0, ds_ptr arg1) {
    void *temp_r2;

    if (arg1 == NULL) {
        DS_FIELD_W(s32, arg0, 0, 0);
        DS_FIELD_W(s32, arg0, 4, 0);
        DS_FIELD_W(s32, arg0, 8, 0);
        return;
    }
    temp_r2 = DS_FIELD_R(ds_ptr, arg1, 0x20);
    if (temp_r2 == NULL) {
        DS_FIELD_W(s32, arg0, 0, (s32) DS_FIELD_R(s32, arg1, 0xB0));
        DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, arg1, 0xB4));
        DS_FIELD_W(s32, arg0, 8, (s32) DS_FIELD_R(s32, arg1, 0xB8));
        return;
    }
    DS_FIELD_W(s32, arg0, 0, (s32) DS_FIELD_R(s32, temp_r2, 4));
    DS_FIELD_W(s32, arg0, 4, (s32) DS_FIELD_R(s32, temp_r2, 8));
    DS_FIELD_W(s32, arg0, 8, (s32) DS_FIELD_R(s32, temp_r2, 0xC));
}
