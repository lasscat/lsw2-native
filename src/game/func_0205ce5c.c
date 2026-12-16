/* Converted from lsw2-cpp (func_0205ce5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_input_set_player_count(ds_ptr arg0, s8 arg1) {
    DS_FIELD_W(s8, arg0, 0x29, arg1);
}
