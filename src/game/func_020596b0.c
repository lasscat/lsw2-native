/* Converted from lsw2-cpp (func_020596b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020596b0(s32 arg0, ds_ptr arg1) {
    ds_ptr temp_r0;

    temp_r0 = (ds_ptr) func_02067080(arg0, DS_FIELD_R(u8, arg1, 0u), DS_FIELD_R(u8, arg1, 1u));
    if (temp_r0 != 0u) {
        DS_FIELD_W(s32, temp_r0, 8u, (s32) ((u32) DS_FIELD_R(s32, temp_r0, 8u) & ~1u));
    }
}
