/* Converted from lsw2-cpp (func_02057c4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057c4c(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    func_020a9964(game_camera_get(), *arg1);
}
