/* Converted from lsw2-cpp (func_020016f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_state_drain_slot_stack(void) {
    if (DS_GLOBAL(s32, data_027e02a0) == 0) {
        return;
    }
    do {
        game_state_pop_slot();
    } while (DS_GLOBAL(s32, data_027e02a0) != 0);
}
