/* Converted from lsw2-cpp (func_02058694) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02058694(s32 arg0, ds_ptr arg1) {
    func_02086234(DS_ADDR(data_02104d90), DS_FIELD_R(u8, arg1, 1), game_save_get_byte_flag(DS_ADDR(data_02104d90), DS_FIELD_R(u8, arg1, 0)));
}
