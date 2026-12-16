/* Converted from lsw2-cpp (func_0207de1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207de1c(ds_ptr arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r7;
    s32 var_r8;

    DS_FIELD_W(s32, arg0, 0x2C, 0x8C);
    var_r7                       = 0;
    var_r8                       = 0x45;
    do {
        if (((game_save_has_flag(DS_ADDR(data_02104d90), 0xA) == 0) || (var_r7 != 0)) &&
            (((u32) DS_FIELD_R(u32, arg0, 0) < 0xFU) || (var_r7 != 0))) {
            temp_r0 = DS_FIELD_R(s32, arg0, 8);
            if (var_r7 == arg1) {
                func_0206574c(temp_r0, 3, -2);
            } else {
                func_0206574c(temp_r0, 0, -2);
            }
            DS_FIELD_W(s32, arg0, 0x2C, func_02065be8(DS_FIELD_R(s32, arg0, 8), DS_FIELD_R(s32, arg0, 0x2C), 0x80, var_r8,
                                                         game_text_decode_string(var_r7 + 0x14C), 1));
        }
        var_r7 += 1;
        var_r8 += 0x21;
    } while (var_r7 < 2);
}
