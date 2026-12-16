/* Converted from lsw2-cpp (func_02069be8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02069be8(ds_ptr arg0, s32 arg1) {
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;

    var_r6 = 0xC8;
    var_r7 = 0;
    var_r8 = 0x2B;
    do {
        if (var_r7 == arg1) {
            func_0206574c(DS_FIELD_R(s32, arg0, 0x18), 3, -2);
        } else {
            func_0206574c(DS_FIELD_R(s32, arg0, 0x18), 0, -2);
        }
        func_020661b4(DS_FIELD_R(s32, arg0, 0x18), var_r7 + 1);
        if (var_r7 < 3) {
            var_r6 = func_02065be8(DS_FIELD_R(s32, arg0, 0x18), var_r6, var_r8, 0x50, game_text_decode_string(0x26), 1);
        } else {
            var_r6 = func_02065be8(DS_FIELD_R(s32, arg0, 0x18), var_r6, 0x80, 0x90, game_text_decode_string(0x58), 1);
        }
        var_r8 += 0x56;
        var_r7 += 1;
    } while (var_r7 < 4);
}
