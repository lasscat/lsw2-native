/* Converted from lsw2-cpp (func_02091b68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02091b68(s32 arg0, s32 arg1) {
    void *temp_r2;
    void *temp_r3;

    temp_r3                           = arg0 + (arg1 * 4);
    temp_r2                           = DS_FIELD_R(ds_ptr, temp_r3, 0x4C);
    DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) | 2));
    DS_FIELD_W(ds_ptr, temp_r3, 0x4C, NULL);
}
