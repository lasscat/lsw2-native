/* Converted from lsw2-cpp (func_020701a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020701a0(ds_ptr arg0) {
    s32 temp_r4;

    func_0205365c(arg0 + 0x28, 0);
    func_0206574c(arg0 + 0x5C, 6, -2);
    temp_r4 = func_02065be8(arg0 + 0x5C, 1, 0x7F, 0xC, game_text_decode_string(0x74), 1);
    func_0206574c(arg0 + 0x5C, 0, -2);
    DS_FIELD_W(s32, arg0, 0x9C, temp_r4);
    DS_FIELD_W(s32, arg0, 0xA0, func_02065be8(arg0 + 0x5C, DS_FIELD_R(s32, arg0, 0x9C), 0x80, 0x98, game_text_decode_string(0x69), 1));
    DS_FIELD_W(s16, DS_ADDR(data_02104d2c), 4, 0);
}
