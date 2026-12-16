/* Converted from lsw2-cpp (func_02076bc0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02076bc0(ds_ptr arg0, s32 arg1) {
    s32 var_r4;

    var_r4 = 3;
    if (arg1 != 0) {
        var_r4 = 6;
    }
    func_020660c0(arg0 + 0x54, 0xC, 0x15, 0xA, 0x30);
    func_020660c0(arg0 + 0x54, 0xC, 0x16, 0xA, 0x30);
    func_0206574c(arg0 + 0x54, var_r4, -2);
    func_02065be8(arg0 + 0x54, DS_FIELD_R(u16, arg0, 0x84), 0x80, 0xA8, game_text_decode_string(0x69), 1);
}
