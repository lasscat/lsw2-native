/* Converted from lsw2-cpp (func_0206fbb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206fbb4(ds_ptr arg0) {
    if ((u32) DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6) <= 1U) {
        return;
    }
    DS_FIELD_W(s32, arg0, 0x8C, 5);
    func_02073054(DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6));
    game_input_set_player_count(DS_ADDR(data_021027f8), DS_FIELD_R(u8, DS_ADDR(data_02104d2c), 6));
}
