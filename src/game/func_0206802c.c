/* Converted from lsw2-cpp (func_0206802c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206802c(ds_ptr arg0) {
    s32 temp_r2;
    s32 temp_r4;

    temp_r4 = DS_FIELD_R(s32, game_camera_get(), 0x21C);
    temp_r2 = DS_FIELD_R(s32, game_camera_get(), 0x220);
    if ((DS_FIELD_R(s32, arg0, 0x48) == temp_r4) && (temp_r2 == DS_FIELD_R(s32, arg0, 0x4C))) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x48, temp_r4);
    DS_FIELD_W(s32, arg0, 0x4C, temp_r2);
}
