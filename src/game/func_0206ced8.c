/* Converted from lsw2-cpp (func_0206ced8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206ced8(ds_ptr arg0) {
    game_display_clear_control_bits(DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0x54) << 5), 0x2000);
    func_020540b4(DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0x54) << 5), 0, 0);
}
