/* Converted from lsw2-cpp (func_020536a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020536a8(ds_ptr arg0, s32 arg1) {
    if (arg1 != 0) {
        func_02053f44(DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0) << 5),
                      0x100U << DS_FIELD_R(s32, arg0, 4));
    } else {
        game_display_clear_control_bits(DS_ADDR(data_02101b78) + ((u32)DS_FIELD_R(s32, arg0, 0) << 5),
                      0x100U << DS_FIELD_R(s32, arg0, 4));
    }
}
