/* Converted from lsw2-cpp (func_02067c68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02067c68(ds_ptr arg0) {
    u32 idx;
    u32 shift;

    if (func_02067d20(arg0) == 0) {
        return;
    }
    shift = (u32)DS_FIELD_R(s32, arg0, 4);
    idx   = (u32)DS_FIELD_R(s32, arg0, 0);
    game_display_clear_control_bits(DS_ADDR(data_02101b78) + (idx << 5), (s32)(0x2000u << shift));
}
