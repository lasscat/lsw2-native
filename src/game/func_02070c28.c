/* Converted from lsw2-cpp (func_02070c28) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02070c28(s32 arg0) {
    func_0206574c(arg0 + 0x5C, 6, -2);
    func_02065be8(arg0 + 0x5C, 1, 0x7F, 0xC, game_text_decode_string(0x7A), 1);
    func_0206574c(arg0 + 0x5C, 0, -2);
    DS_FIELD_W(s16, DS_ADDR(data_02104d2c), 2, 0);
}
