/* Converted from lsw2-cpp (func_02033d24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02033d24(ds_ptr arg0) {
    void *temp_r1;
    void *temp_r2;

    DS_FIELD_W(s8, arg0, 0xD, 0);
    temp_r2                      = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) | 0x200));
    temp_r1                      = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) | 0x800000));
}
