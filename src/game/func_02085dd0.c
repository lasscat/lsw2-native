/* Converted from lsw2-cpp (func_02085dd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_read_slot_record(ds_ptr arg0, ds_ptr arg1) {
    game_save_stream_read(arg1, 0xC);
    DS_FIELD_W(u8, arg0, 0x455D, (u8) DS_FIELD_R(u8, arg1, 8));
    DS_FIELD_W(u8, arg0, 0x455E, (u8) DS_FIELD_R(u8, arg1, 9));
}
