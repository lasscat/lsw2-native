/* Converted from lsw2-cpp (func_02086184) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_set_active_slot(ds_ptr arg0, s8 arg1) {
    DS_FIELD_W(s8, DS_ADDR(data_02104364), 0x4E, arg1);
    DS_FIELD_W(s8, arg0, 0x443C, 1);
}
