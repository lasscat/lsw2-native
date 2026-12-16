/* Converted from lsw2-cpp (func_0206b5c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206b5c4(ds_ptr arg0) {
    if (DS_FIELD_R(s32, arg0, 0x18) != 2) {
        return;
    }
    game_state_request_transition(DS_ADDR(data_02102900), 0xF, 0, 0, 0, 0);
    game_state_request_transition(DS_ADDR(data_02102900), 0x1C, 1, 0x1A, 0x4A, 0);
}
