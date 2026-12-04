/* Converted from lsw2-cpp (func_0201785c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0201785c(ds_ptr arg0) {
    s32 var_r3;
    u16 temp_r2;
    u32 var_lr;
    u32 var_r5;
    u8 temp_r3;
    ds_ptr temp_r0;

    temp_r2 = DS_FIELD_R(u16, arg0, 0x212);
    if ((temp_r2 == 0x165) || (temp_r2 == 8) || (temp_r2 == 0x4B)) {
        return 0;
    }
    temp_r0 = (ds_ptr) func_02017800(arg0, 0);
    if (temp_r0 != 0) {
        if (DS_FIELD_R(s8, temp_r0, 0x1D8) != DS_FIELD_R(u8, temp_r0, 0x1DC)) {
            var_r5 = 0;
            var_lr = 0;
            do {
                temp_r3 = DS_FIELD_R(u8, temp_r0, 0x1DE + var_lr * 2);
                if ((temp_r3 == 0xFF) || (DS_FIELD_R(u8, temp_r0, 0x1DF + var_lr * 2) == 0)) {
                    var_r3 = 0;
                } else {
                    var_r3 = 1;
                }
                if (var_r3 != 0) {
                    var_r5 += 1;
                }
                var_lr += 1;
            } while (var_lr < 0x19U);
            if (var_r5 > 1U) {
                return func_02017820((s32) temp_r0, (s32) arg0);
            }
        }
    }
    return 0;
}
