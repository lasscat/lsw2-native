/* Converted from lsw2-cpp (func_02059d08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059d08(void) {
    game_state_request_transition(DS_ADDR(data_02102900), 0xF, 0, 0, 0, 0);
    game_state_request_transition(DS_ADDR(data_02102900), 0x1C, 1, 0x1A, 0xE, 0);
}
