/* Converted from lsw2-cpp (func_02069cac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_activate_slot(s32 arg0, s32 arg1) {
    if (func_020861a0(DS_ADDR(data_02104d90), arg1) == 0) {
        func_02085948(DS_ADDR(data_02104d90));
        if (game_save_load_slot(DS_ADDR(data_02104d90), arg1) != 0) {
            func_02086184(DS_ADDR(data_02104d90), arg1);
            game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 6, 0xE, 0);
            game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
            return 1;
        }
    }
    return 0;
}
