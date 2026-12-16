/* Converted from lsw2-cpp (func_02057ab0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057ab0(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    u8 temp_r4;

    temp_r4                                 = *arg1;
    DS_FIELD_W(u8, game_camera_get(), 0x241, temp_r4);
}
