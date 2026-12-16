/* Converted from lsw2-cpp (func_02056ed4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056ed4(s32 arg0, ds_ptr arg1) {
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r2;
    u8 temp_r1;

    temp_r1 = DS_FIELD_R(u8, arg1, 1);
    if ((temp_r1 == 1) && (DS_FIELD_R(u8, arg1, 0) == 0x31)) {
        if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4) != 0u) {
            var_r0 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4), 4);
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0x13) {
            return;
        }
        goto block_9;
    }
block_9:
    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4) != 0u) {
        var_r2 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 4), 4);
    } else {
        var_r2 = 0;
    }
    if (DS_FIELD_R(u8, arg1, 0) == var_r2) {
        return;
    }
    if (temp_r1 == 0) {
        if (DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0) != 0u) {
            var_r0_2 = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02102900), 0), 4);
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 4) {
            func_02088b84(DS_ADDR(data_02104df4), (u8) game_world_get_level_id(DS_ADDR(data_0210930c)));
        }
    }
    game_state_request_transition(DS_ADDR(data_02102900), DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1), DS_FIELD_R(u8, arg1, 2),
                  (s32) DS_FIELD_R(u8, arg1, 3), 0);
}
