/* Converted from lsw2-cpp (func_02077088) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02077088(ds_ptr arg0) {
    if (func_0207a8c4(arg0) != 0) {
        return;
    }
    if (game_input_is_just_pressed((s32) DS_ADDR(data_021027f8), 2, 4) != 0) {
        func_02087044((s32) DS_ADDR(data_02104d90));
        game_state_request_transition((s32) DS_ADDR(data_02102900), 0x30, 1, 0, 1, 0);
        game_audio_play_sfx(0xb5, 0);
        return;
    }
    if (func_020780a4(arg0) != 0) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0xd0) < 3u) {
        if (func_020782a8(arg0) != 0) {
            return;
        }
    }
    if (DS_FIELD_R(u8, arg0, 0xd0) == 3u) {
        if (func_020784b8(arg0) != 0) {
            return;
        }
    }
    func_02077170(arg0);
}
