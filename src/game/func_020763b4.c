/* Converted from lsw2-cpp (func_020763b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020763b4(ds_ptr arg0) {
    if ((game_viewer_update_touch_rotation(arg0) == 0) && (game_input_is_just_pressed(DS_ADDR(data_021027f8), 0x400, 4) == 0)) {
        return;
    }
    func_02063ae0(0, 0);
    game_state_request_transition(DS_ADDR(data_02102900), 0x30, 1, 0, 0, 0);
}
