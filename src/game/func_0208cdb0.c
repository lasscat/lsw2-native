/* Converted from lsw2-cpp (func_0208cdb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "game_protos.h"

void game_state_step_level(ds_ptr arg0) {
    s32 var_r0;

    if (DS_GLOBAL(s32, data_027e02a8) & 3) {
        return;
    }
    if (ds_debug_is_world_frozen()) {
        return;
    }
    if ((game_save_is_extra_enabled(DS_ADDR(data_02104d90), 2) != 0) || (DS_GLOBAL(s32, data_02104d90) & 2)) {
        func_020613e8(DS_ADDR(data_027e03a0));
    }
    func_02090c1c(DS_ADDR(data_0210930c));
    func_020680fc(DS_ADDR(data_027e0864));
    func_020b352c(DS_ADDR(data_027e0bd0));
    if (DS_FIELD_R(s32, arg0, 8) != 0x10) {
        func_0208b0b8(arg0 + 0x2C);
    }
    func_02063b94(DS_ADDR(data_02104434));
    func_020b9c90(DS_ADDR(data_0210db30));
    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4) != 0u) {
        var_r0 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4), 4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0x1E) {
        return;
    }
    if (func_02093bd8(DS_ADDR(data_0210930c)) == 0) {
        return;
    }
    func_0208cecc(arg0);
}
