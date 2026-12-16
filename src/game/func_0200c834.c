/* Converted from lsw2-cpp (func_0200c834) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_actor_clear_slot_flag(s32 arg0, s32 arg1) {
    DS_FIELD_W(s8, ((arg1 * 0x28) + arg0), 0x1DF, 0);
}
