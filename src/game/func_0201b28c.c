/* Converted from lsw2-cpp (func_0201b28c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201b28c(ds_ptr arg0, s32 arg1) {
    if (DS_FIELD_R(s32, arg0, 0x20) != arg1) {
        DS_FIELD_W(s32, arg0, 0x20, arg1);
        DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 0x40));
    }
    game_sprite_set_frame(arg0, 0);
}
