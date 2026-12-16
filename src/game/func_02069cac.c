/* Converted from lsw2-cpp (func_02069cac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_activate_slot(s32 arg0, s32 arg1) {
    if (game_save_is_slot_empty(DS_ADDR(data_02104d90), arg1) == 0) {
        game_save_reset_state(DS_ADDR(data_02104d90));
        if (game_save_load_slot(DS_ADDR(data_02104d90), arg1) != 0) {
            game_save_set_active_slot(DS_ADDR(data_02104d90), arg1);
            game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 6, 0xE, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}
