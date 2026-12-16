/* Converted from lsw2-cpp (func_020574c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020574c4(s32 arg0, ds_ptr arg1_va) {
    s32 x;
    s32 y;
    s32 z;
    ds_ptr g;

    func_020a99bc(game_camera_get(), 4u);
    x = (s32) ((u32) (s32) DS_FIELD_R(s16, arg1_va, 0u) << 12);
    y = (s32) ((u32) (s32) DS_FIELD_R(s16, arg1_va, 2u) << 12);
    z = (s32) ((u32) (s32) DS_FIELD_R(s16, arg1_va, 4u) << 12);
    g = game_camera_get();
    DS_FIELD_W(s32, g, 0x264u, x);
    DS_FIELD_W(s32, g, 0x268u, y);
    DS_FIELD_W(s32, g, 0x26Cu, z);
}
