/* Converted from lsw2-cpp (func_02085cb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_try_store_active_slot(ds_ptr arg0, s32 arg1) {
    if (DS_FIELD_R(u8, arg0, 0x443C) != 0) {
        game_save_store_slot(arg0, DS_FIELD_R(u8, DS_ADDR(data_02104364), 0x4E));
        return 1;
    }
    game_state_request_transition(DS_ADDR(data_02102900), 0x13, 1, arg1, 0, 0);
    DS_FIELD_W(s8, arg0, 0x2BB5, 0);
    return 0;
}
