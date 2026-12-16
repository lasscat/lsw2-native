/* Converted from lsw2-cpp (func_020b111c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b111c(ds_ptr arg0, s32 arg1) {
    if ((DS_FIELD_R(u8, arg0, 8) != 0) && (arg1 != 0)) {
        func_02088b84(DS_ADDR(data_02104df4), game_world_get_level_id(DS_ADDR(data_0210930c)));
        game_state_request_transition(DS_ADDR(data_02102900), 4, 0, 0xE, (s32) game_world_get_level_id(DS_ADDR(data_0210930c)), 0);
    }
    func_02072bc8();
    DS_FIELD_W(s8, arg0, 6, 0);
    DS_FIELD_W(s8, arg0, 7, 0);
    DS_FIELD_W(u8, arg0, 8, 0U);
    DS_FIELD_W(s8, arg0, 0xD, 0);
    game_save_set_flag(DS_ADDR(data_02104d90), 0xB, 0);
}
