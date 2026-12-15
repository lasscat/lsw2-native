/* Converted from lsw2-cpp (func_02063118) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_stream_read(s32 arg0, s32 arg1) {
    if ((s32) DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x54) > 0) {
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x50, (s32) (DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x50) + 1));
        DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x54, 0);
    }
    func_0205e6e0(arg0, DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x50), arg1);
    DS_FIELD_W(s32, DS_ADDR(data_02104364), 0x50, (s32) (DS_FIELD_R(s32, DS_ADDR(data_02104364), 0x50) + arg1));
}
