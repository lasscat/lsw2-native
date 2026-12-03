/* Converted from lsw2-cpp (func_02018680) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02018680(ds_ptr arg0) {
    s32 temp_r0;
    s32 var_r5;
    temp_r0 = DS_FIELD_R(u8, arg0, 7);
    if (temp_r0 != 0) {
        temp_r0                  = temp_r0 - 1;
        DS_FIELD_W(u8, arg0, 7, temp_r0);
        if ((temp_r0 & 0xFF) == 0) {
            DS_FIELD_W(s8, DS_FIELD_R(ds_ptr, arg0, 0), 0x39C, 0);
        }
    }
    var_r5 = DS_FIELD_R(u8, arg0, 8);
    if (var_r5 == 0) {
        return;
    }
    if (DS_FIELD_R(u8, arg0, 7) != 0) {
        return;
    }
    DS_FIELD_W(u8, arg0, 8, 0);
    if (var_r5 <= 0) {
        return;
    }
    do {
        var_r5 -= 1;
        func_02018620(arg0);
    } while (var_r5 > 0);
}
