/* Converted from lsw2-cpp (func_02057194) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057194(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s32 temp_r4;
    s32 var_r0;

    temp_r4 = func_02066ff0(arg0, *arg1, 0);
    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4) != 0u) {
        var_r0 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4), 4);
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0x1E) {
        return;
    }
    func_0206dd60();
    game_state_request_transition(DS_ADDR(data_02102900), 0x1E, 1, temp_r4, 0, 0);
    DS_FIELD_W(s32, DS_ADDR(data_02102900), 0x84, 1);
}
