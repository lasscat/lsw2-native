/* Converted from lsw2-cpp (func_02059084) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02059084(ds_ptr arg0, ds_ptr arg1) {
    s32 temp_r0;
    s32 var_r6;
    u8 temp_r2;
    u32 var_r7;
    u8 var_r8;
    u8 var_r1;
    s32 base;

    temp_r2 = DS_FIELD_R(u8, arg1, 0);
    base    = DS_FIELD_R(s32, arg0, 4);
    if (temp_r2 == 0) {
        var_r8 = 0;
    } else {
        var_r8 = DS_FIELD_R(u8, DS_FIELD_R(s32, base, 0x2C) + ((temp_r2 - 1) * 8), 5);
    }
    var_r7 = 1;
    if ((u32) var_r8 < 1U) {
        return;
    }
    var_r6 = temp_r2 - 1;
    do {
        temp_r0 = func_02067080(arg0, var_r6, var_r7);
        if (temp_r0 != 0) {
            var_r1 = DS_FIELD_R(u8, arg1, 1);
            if (var_r1 == 0xC) {
                var_r1 = *DS_PTR(u8, DS_ADDR(data_020ee898) + (DS_FIELD_R(u8, temp_r0, 0x6BB) * 4));
            }
            func_0202c498(temp_r0 + 0x5E0, var_r1);
        }
        var_r7 += 1;
    } while (var_r7 <= (u32) var_r8);
}
