/* Converted from lsw2-cpp (func_02042d64) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02042d64(ds_ptr arg0) {
    s32 temp_r4;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe240));
    temp_r4                        = DS_FIELD_R(s32, arg0, 0x14);
    if (temp_r4 != 0) {
        func_020aa7c0(game_camera_get(), temp_r4);
    }
    func_0205e84c(arg0);
    return arg0;
}
