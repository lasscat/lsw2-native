/* Converted from lsw2-cpp (func_02058874) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02058874(void) {
    ds_ptr r0;
    ds_ptr r1;

    r0 = game_camera_get();
    r1 = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358), (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2Au) * 4u);
    game_camera_set_target(r0, r1);
    func_020a99a8(game_camera_get());
}
