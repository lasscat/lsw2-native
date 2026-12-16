/* Converted from lsw2-cpp (func_02086244) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u8 game_save_get_byte_flag(s32 arg0, s32 arg1) {
    return DS_FIELD_R(u8, (arg0 + arg1), 0x4524);
}
