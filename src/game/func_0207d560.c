/* Converted from lsw2-cpp (func_0207d560) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207d560(void) {
    ds_ptr temp_r0;

    temp_r0                          = game_camera_get();
    DS_FIELD_W(s8, temp_r0, 0x1B0, 0);
    DS_FIELD_W(s32, temp_r0, 0x1AC, (s32) (DS_FIELD_R(s32, temp_r0, 0x1AC) | 4));
    G3X_SetClearColor(0, 0x1F, 0x7FFF, 0x3F, 0);
}
