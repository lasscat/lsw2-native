/* Converted from lsw2-cpp (func_02071184) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02071184(ds_ptr arg0) {
    s32 var_r8;
    u8 var_r9;

    func_0206574c(arg0 + 0x5C, 6, -2);
    var_r8 = func_02065be8(arg0 + 0x5C, 1, 0x7F, 0xC, game_text_decode_string(0x79), 1);
    func_0206574c(arg0 + 0x5C, 0, -2);
    var_r9 = 0;
    do {
        if (var_r9 == DS_FIELD_R(s32, arg0, 0x90)) {
            func_0206574c(arg0 + 0x5C, 3, -2);
        } else {
            func_0206574c(arg0 + 0x5C, 0, -2);
        }
        var_r8 = func_02065be8(arg0 + 0x5C, var_r8, DS_FIELD_R(s32, DS_ADDR(data_020edf54), (u32)var_r9 << 2),
                               DS_FIELD_R(s32, DS_ADDR(data_020edf44), (u32)var_r9 << 2),
                               game_text_decode_string(DS_FIELD_R(s32, DS_ADDR(data_020edf34), (u32)var_r9 << 2)), 0);
        var_r9 += 1;
    } while ((u32) var_r9 < 4U);
}
