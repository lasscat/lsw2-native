/* Converted from lsw2-cpp (func_0207c054) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207c054(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0xDD) == 0) {
        game_save_is_character_unlocked(DS_ADDR(data_02104d90), DS_FIELD_R(u8, arg0, 0xDC) + 0x49);
        game_state_request_transition(DS_ADDR(data_02102900), 9, 0, DS_FIELD_R(u8, arg0, 0xDC), 0, 0);
        game_state_request_transition(DS_ADDR(data_02102900), 0xA, 1, 0, 0, 0);
        return;
    }
    if (game_save_is_character_unlocked(DS_ADDR(data_02104d90), DS_FIELD_R(u8, arg0, 0xDC) + 0x49) != 0) {
        game_dialog_open(DS_ADDR(data_02102900), 1, 0x35, -1, 2, 0);
        DS_FIELD_W(s8, arg0, 0xDE, 0);
    } else {
        DS_FIELD_W(s8, arg0, 0xDF, 0);
    }
}
