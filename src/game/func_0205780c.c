/* Converted from lsw2-cpp (func_0205780c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205780c(s32 arg0, ds_ptr arg1_va) {
    s32 x = (s32) ((u32) (s32) DS_FIELD_R(s16, arg1_va, 0u) << 12);
    s32 y = (s32) ((u32) (s32) DS_FIELD_R(s16, arg1_va, 2u) << 12);
    s32 z = (s32) ((u32) (s32) DS_FIELD_R(s16, arg1_va, 4u) << 12);
    ds_ptr g = game_camera_get();

    DS_FIELD_W(s32, g, 0x2B0u, x);
    DS_FIELD_W(s32, g, 0x2B4u, y);
    DS_FIELD_W(s32, g, 0x2B8u, z);
}
