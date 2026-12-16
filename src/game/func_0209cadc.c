/* Converted from lsw2-cpp (func_0209cadc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209cadc(ds_ptr arg0) {
    s32 var_r8;
    u8 var_r9;

    var_r8 = 1;
    var_r9 = 0;
    do {
        if ((var_r9 == DS_FIELD_R(u8, arg0, 0x8C)) && (DS_ICALL(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_GLOBAL(ds_ptr, data_021092f4), 0), 0x1C), s32 (*)(ds_ptr), DS_GLOBAL(ds_ptr, data_021092f4)) == 0)) {
            func_0206574c(arg0 + 0x30, 3, -2);
        } else {
            func_0206574c(arg0 + 0x30, 0, -2);
        }
        var_r8 = func_02065be8(arg0 + 0x30, var_r8, 0x80, (var_r9 * 0x1C) + 0x3A, game_text_decode_string(var_r9 + 0x2A5), 1);
        var_r9 += 1;
    } while ((u32) var_r9 < 4U);
}
