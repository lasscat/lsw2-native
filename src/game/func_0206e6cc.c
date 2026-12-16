/* Converted from lsw2-cpp (func_0206e6cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206e6cc(ds_ptr arg0, s32 arg1) {
    s32 temp_r0;
    u32 var_r7;
    s32 var_r8;

    DS_FIELD_W(s32, arg0, 0x20, 0xF0);
    var_r7                       = 0;
    var_r8                       = 0x48;
    do {
        temp_r0 = DS_FIELD_R(s32, arg0, 0xC);
        if (var_r7 == arg1) {
            func_0206574c(temp_r0, 3, -2);
        } else {
            func_0206574c(temp_r0, 0, -2);
        }
        if ((var_r7 == 0) && (DS_FIELD_R(u8, arg0, 0x24) == 0)) {
            DS_FIELD_W(s32, arg0, 0x20, func_02065be8(DS_FIELD_R(s32, arg0, 0xC), DS_FIELD_R(s32, arg0, 0x20), 0x80, 0x48, game_text_decode_string(0x37), 1));
        } else {
            if (DS_FIELD_R(u8, arg0, 0x24) == 0) {
                func_0206574c(DS_FIELD_R(s32, arg0, 0xC), 0xC, -2);
            }
            DS_FIELD_W(s32, arg0, 0x20, func_02065be8(DS_FIELD_R(s32, arg0, 0xC), DS_FIELD_R(s32, arg0, 0x20), 0x80,
                                                         var_r8, game_text_decode_string(var_r7 + 0x38), 1));
        }
        var_r8 += 0x20;
        var_r7 += 1;
    } while (var_r7 < 2U);
}
