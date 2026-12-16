/* Converted from lsw2-cpp (func_02092b68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_party_queue_slot_selector(s32 arg0, s32 arg1, s8 arg2) {
    DS_FIELD_W(s8, (arg0 + arg1), 0x92E, arg2);
}
