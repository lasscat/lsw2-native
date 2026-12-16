/* Converted from lsw2-cpp (func_02059d5c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059d5c(s32 arg0, ds_ptr arg1) {
    game_state_queue_slot_message(DS_ADDR(data_02102900), 0, 0x15, 3, (s32) DS_FIELD_R(u8, arg1, 0), (s32) DS_FIELD_R(u8, arg1, 1),
                  (s32) DS_FIELD_R(u8, arg1, 2));
}
