/* Converted from lsw2-cpp (func_0205ecc4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_state_request_transition(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    game_state_push_slot(arg2);
    game_state_set_pending_transition(arg0, arg1, arg3, arg4, arg5);
    game_state_pop_slot();
}
