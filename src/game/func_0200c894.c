/* Converted from lsw2-cpp (func_0200c894) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0200c894(s32 arg0, s32 arg1) {
    ds_ptr temp_r2;
    ds_ptr temp_r3;

    temp_r3     = (u32)arg1 * 0x38u;
    temp_r2     = (u32)arg0 + 0x3D0u;
    DS_FIELD_W(s8, temp_r2 + temp_r3, 0, DS_FIELD_R(s8, temp_r2 + temp_r3, 0) - 1);
    if (DS_FIELD_R(s8, temp_r2 + temp_r3, 0) == 0) {
        DS_FIELD_W(s8, (u32)arg0 + temp_r3, 0x3CD, 0);
    }
}
