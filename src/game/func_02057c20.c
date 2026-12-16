/* Converted from lsw2-cpp (func_02057c20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057c20(ds_ptr arg0, ds_ptr arg1) {
    func_020a042c(game_camera_get(), DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x38) + (DS_PTR(u8, arg1)[0] * 8), 1);
}
