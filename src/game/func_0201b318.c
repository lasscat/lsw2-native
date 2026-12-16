/* Converted from lsw2-cpp (func_0201b318) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_sprite_set_frame(ds_ptr arg0, u8 arg1) {
    if ((DS_FIELD_R(u8, arg0, 0x1B) != arg1) || ((DS_FIELD_R(s32, arg0, 8) & 0x40) == 0x40)) {
        DS_FIELD_W(u8, arg0, 0x1B, arg1);
        DS_FIELD_W(u8, arg0, 0x18, (u8) DS_FIELD_R(u8, arg0, 0x19));
        if (DS_FIELD_R(u8, arg0, 0x1A) != DS_FIELD_R(u8, arg0, 0x1B)) {
            DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) | 0x40));
        }
    }
    DS_FIELD_W(s32, arg0, 8, (s32) (DS_FIELD_R(s32, arg0, 8) & ~0x10000));
}
