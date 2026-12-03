/* Converted from lsw2-cpp (func_0205634c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205634c(s32 arg0, ds_ptr arg1) {
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    if (DS_FIELD_R(u8, arg1, 2) != 0) {
        DS_FIELD_W(s32, temp_r0, 8, (s32) (DS_FIELD_R(s32, temp_r0, 8) | 0x20));
        return;
    }
    DS_FIELD_W(s32, temp_r0, 8, (s32) (DS_FIELD_R(s32, temp_r0, 8) & ~0x20));
    DS_FIELD_W(s8, temp_r0, 0x40, 0);
}
