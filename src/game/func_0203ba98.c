/* Converted from lsw2-cpp (func_0203ba98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0203ba98(ds_ptr arg0) {
    ds_ptr temp_r1;

    func_0203babc(arg0, 1);
    temp_r1                      = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(s32, temp_r1, 8, (s32) (DS_FIELD_R(s32, temp_r1, 8) & ~0x20));
}
