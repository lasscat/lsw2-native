/* Converted from lsw2-cpp (func_0207c118) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207c118(ds_ptr arg0) {
    if (DS_FIELD_R(u8, arg0, 0xDD) == 0) {
        game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 4, 0xE, 1);
        game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
        return;
    }
    game_dialog_open(DS_ADDR(data_02102900), 1, 0x36, -1, 2, 0);
    DS_FIELD_W(s8, arg0, 0xDE, 1);
}
