/* Converted from lsw2-cpp (func_020016c0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_state_pop_slot(void) {
    s32 temp_r3;

    temp_r3 = DS_GLOBAL(s32, data_027e02a0) - 1;
    DS_GLOBAL(s32, data_027e02a0) = temp_r3;
    DS_GLOBAL(s32, data_027e02a4) = DS_FIELD_R(s32, DS_ADDR(data_027e02ac), temp_r3 * 4);
}
