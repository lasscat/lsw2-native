/* Converted from lsw2-cpp (func_020ba7c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020ba7c8(void) {
    return DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x30) - DS_FIELD_R(s32, DS_ADDR(data_0210db84), 0x28);
}
