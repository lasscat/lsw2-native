/* Converted from lsw2-cpp (func_02057a28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057a28(ds_ptr arg0, ds_ptr arg1) {
    s16 temp_r4;
    u8 temp_r6;

    func_020a99bc(game_camera_get(), 1);
    func_020a9920(game_camera_get());
    DS_FIELD_W(s32, game_camera_get(), 0x220, 0);
    DS_FIELD_W(s32, game_camera_get(), 0x21C, 0);
    temp_r6                                  = DS_FIELD_R(u8, arg1, 2);
    DS_FIELD_W(u8, game_camera_get(), 0x241, temp_r6);
    func_020a0418(game_camera_get(), DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x38) + (DS_FIELD_R(u8, arg1, 3) * 8), 1);
    temp_r4 = DS_FIELD_R(s16, arg1, 0);
    if ((s32) temp_r4 <= 0) {
        return;
    }
    func_020a042c(game_camera_get(), DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x38) + (temp_r4 * 8), 1);
}
