/* Converted from lsw2-cpp (func_02068268) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02068268(ds_ptr arg0, u16 arg1) {
    if (arg1 == 0xC9) {
        func_020b9068(DS_FIELD_R(s32, arg0, 0xC));
        DS_FIELD_W(s32, arg0, 0xC, -1);
    } else if ((DS_FIELD_R(u16, arg0, 8) != arg1) || (func_020b9304(DS_FIELD_R(s32, arg0, 0xC)) == 0)) {
        DS_FIELD_W(s32, arg0, 0xC, game_audio_play_sfx(arg1, 0));
    }
    DS_FIELD_W(u16, arg0, 8, arg1);
}
