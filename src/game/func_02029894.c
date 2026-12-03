/* Converted from lsw2-cpp (func_02029894) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02029894(ds_ptr arg0, ds_ptr arg1) {
    s32 var_r6;
    s32 var_r7;
    volatile s32 sp0;
    s32 temp;
    ds_ptr temp_r1;

    var_r6 = 1;
    var_r7 = var_r6;
    sp0    = 0xA000;
    if ((func_0200aef8(arg1 + 0xB0, arg0 + 0x7C, 0xA000) != 0) && (DS_FIELD_R(u8, arg1, 0x5D6) == 0)) {
        var_r7 = 0;
    }
    if ((var_r7 == 0) && ((DS_GLOBAL(s32, data_02104d90) & 1) == 0)) {
        var_r6 = 0;
    }
    if (var_r6 != 0) {
        temp_r1 = arg1 + 0xB0;
        if ((arg0 + 0x7C) != temp_r1) {
            DS_FIELD_W(s32, arg0, 0x7C, DS_FIELD_R(s32, temp_r1, 0));
            DS_FIELD_W(s32, arg0, 0x80, DS_FIELD_R(s32, temp_r1, 4));
            DS_FIELD_W(s32, arg0, 0x84, DS_FIELD_R(s32, temp_r1, 8));
        }
        DS_FIELD_W(u8, arg0, 0x92, 0);
    } else {
        temp                        = DS_FIELD_R(u8, arg0, 0x92) + 1;
        DS_FIELD_W(u8, arg0, 0x92, temp);
        if (((u32) temp & 0xFF) >= 0x5A) {
            temp_r1 = arg1 + 0xB0;
            if ((arg0 + 0x7C) != temp_r1) {
                DS_FIELD_W(s32, arg0, 0x7C, DS_FIELD_R(s32, temp_r1, 0));
                DS_FIELD_W(s32, arg0, 0x80, DS_FIELD_R(s32, temp_r1, 4));
                DS_FIELD_W(s32, arg0, 0x84, DS_FIELD_R(s32, temp_r1, 8));
            }
            DS_FIELD_W(u8, arg0, 0x92, 0);
            if ((DS_FIELD_R(s32, arg1, 0x1B8) & 2) && (func_020296a4(arg0, arg1, 2) != 0)) {
                return 1;
            }
        }
    }
    return 0;
}
