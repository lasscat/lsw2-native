/* Converted from lsw2-cpp (func_02001688) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_state_push_slot(s32 arg0) {
    s32 temp_r4;

    temp_r4 = DS_GLOBAL(s32, data_027e02a0);
    DS_GLOBAL(s32, data_027e02a0) = temp_r4 + 1;
    DS_FIELD_W(s32, DS_ADDR(data_027e02ac), temp_r4 * 4, DS_GLOBAL(s32, data_027e02a4));
    DS_GLOBAL(s32, data_027e02a4) = arg0;
}
