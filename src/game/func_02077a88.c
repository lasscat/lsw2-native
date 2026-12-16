/* Converted from lsw2-cpp (func_02077a88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02077a88(s32 arg0) {
    s32 temp_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r6;

    var_r4 = 0x29;
    func_0205365c(arg0 + 0x28, 0);
    func_0206574c(arg0 + 0xA0, 9, -1);
    func_02065be8(arg0 + 0xA0, 1, 0x80, 0x3D, game_text_decode_string(0x15E), 1);
    var_r5 = 0;
    var_r6 = 0x28;
    do {
        temp_r0 = func_02065be8(arg0 + 0xA0, var_r4, var_r6, 0x68,
                                game_text_decode_string(DS_FIELD_R(s8, (arg0 + var_r5), 0x145) + 0x268), 1);
        var_r5 += 1;
        var_r4 = temp_r0;
        var_r6 += 0x23;
    } while (var_r5 < 6);
}
