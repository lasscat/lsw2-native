/* Converted from lsw2-cpp (func_0201c684) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201c684(ds_ptr arg0, s32 arg1) {
    if (DS_FIELD_R(u8, arg0, 0xA6) != 0) {
        game_sprite_set_frame(arg0, (u8) (DS_FIELD_R(s32, arg0, 0xA0) + arg1));
        return;
    }
    DS_FIELD_W(s32, arg0, 0x14, (s32) ((DS_FIELD_R(s32, arg0, 0x14) & ~0xF000) | (u16) ((DS_FIELD_R(s32, arg0, 0x9C) + arg1) << 0xC)));
}
