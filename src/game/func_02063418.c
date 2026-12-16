/* Converted from lsw2-cpp (func_02063418) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 game_save_read_slot(s32 arg0) {
    game_save_clear_buffer();
    return game_save_read_blocks((arg0 * 0xA) + 2, 0xA, DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x20));
}
