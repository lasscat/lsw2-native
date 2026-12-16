/* Converted from lsw2-cpp (func_02053f60) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_display_clear_control_bits(ds_ptr arg0, s32 arg1) {
    DS_FIELD_W(s32, arg0, 4, (s32) (DS_FIELD_R(s32, arg0, 4) & ~arg1));
    DS_FIELD_W(u8, arg0, 0x1C, (u8) (DS_FIELD_R(u8, arg0, 0x1C) | 1));
}
