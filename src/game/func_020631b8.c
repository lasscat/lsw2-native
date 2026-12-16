/* Converted from lsw2-cpp (func_020631b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_commit_slot(s32 arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;

    temp_r0_3 = func_02063444(arg0);
    if (temp_r0_3 == 0) {
        return temp_r0_3;
    }
    temp_r0_2 = game_save_read_slot(arg0);
    if (temp_r0_2 == 0) {
        return temp_r0_2;
    }
    temp_r0 = func_020633dc(arg0);
    if (temp_r0 == 0) {
        return temp_r0;
    }
    game_save_refresh_slot_record(arg0);
    return temp_r0;
}
