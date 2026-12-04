/* Converted from lsw2-cpp (func_020bb488) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020bb488(s32 channel, s32 tag) {
    DS_UNUSED(tag);
    DS_FIELD_W(u8, DS_ADDR(data_0210dc24), (u32)channel, 0xFFu);
}
