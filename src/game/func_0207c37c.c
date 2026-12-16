/* Converted from lsw2-cpp (func_0207c37c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207c37c(s32 arg0, s32 arg1) {
    s32 var_r1;

    if (arg1 != 0) {
        var_r1 = 3;
    } else {
        var_r1 = 0;
    }
    func_0206574c(arg0 + 0x38, var_r1, 0);
    func_02065be8(arg0 + 0x38, 0x181, 0x80, 0x90, game_text_decode_string(0x58), 1);
}
