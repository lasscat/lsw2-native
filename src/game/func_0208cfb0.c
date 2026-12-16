/* Converted from lsw2-cpp (func_0208cfb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208cfb0(s32 arg0) {
    s32 temp_r4;

    temp_r4 = *DS_PTR(s32, DS_ADDR(data_02109358) + ((u8) arg0 * 4));
    if (temp_r4 == 0) {
        return;
    }
    game_camera_set_target(game_camera_get(), temp_r4);
}
