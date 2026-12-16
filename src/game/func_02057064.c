/* Converted from lsw2-cpp (func_02057064) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02057064(s32 arg0, ds_ptr arg1) {
    game_save_set_flag(DS_ADDR(data_02104d90), DS_FIELD_R(u16, arg1, 0), DS_FIELD_R(u8, arg1, 2));
}
