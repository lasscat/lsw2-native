/* Converted from lsw2-cpp (func_020367e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020367e8(ds_ptr arg0) {
    s32 var_r1;
    s32 var_r2;
    s32 var_r3;
    s32 var_r4;
    u16 var_r5;
    u16 var_r6;
    volatile u16 var_r7;
    s32 var_r8;
    u8 var_r9;

    var_r1 = DS_FIELD_R(s32, arg0, 0x10);
    var_r2 = var_r1;
    if (var_r1 != 0) {
        var_r2 -= 4;
    }
    if (var_r2 != 0) {
        var_r3 = var_r1;
        if (var_r1 != 0) {
            var_r3 -= 4;
        }
        if (DS_FIELD_R(s32, var_r3, 0x6ac) == 0) {
            DS_FIELD_W(u8, arg0, 0xc, DS_FIELD_R(u8, arg0, 0xc) | 1);
            func_0202bd60(DS_FIELD_R(s32, arg0, 4) + 0x608);
            return;
        }
        if (DS_FIELD_R(u8, arg0, 0x21) == 0) {
            var_r4 = var_r1;
            if (var_r1 != 0) {
                var_r4 -= 4;
            }
            DS_FIELD_W(u8, arg0, 0x21, DS_FIELD_R(u8, var_r4, 0x1ad));
        }
    }
    if (DS_FIELD_R(u8, arg0, 0x20) != 0) {
        func_0202bd60(DS_FIELD_R(s32, arg0, 4) + 0x608);
        DS_FIELD_W(u8, arg0, 0xc, DS_FIELD_R(u8, arg0, 0xc) | 1);
        return;
    }
    if (DS_FIELD_R(u8, arg0, 0x22) == 0) {
        if (DS_FIELD_R(u8, DS_FIELD_R(s32, arg0, 4), 0x698) != 0) {
            DS_FIELD_W(u8, arg0, 0x22, 1);
            func_0204a62c(DS_FIELD_R(s32, arg0, 4) + 0x5ce, DS_FIELD_R(s32, arg0, 4));
        }
    }
    if (DS_FIELD_R(u8, arg0, 0x22) != 0) {
        var_r2 = DS_FIELD_R(s32, arg0, 0x18);
        if (var_r2 != 0) {
            var_r2 -= 4;
        }
        var_r4 = DS_FIELD_R(s32, arg0, 4);
        func_0201807c(&var_r6, var_r4, var_r2 + 0xb0, 0);
        var_r5                                             = var_r6;
        DS_FIELD_W(u16, DS_FIELD_R(s32, arg0, 4), 0x6b4, var_r5);
        var_r9                                             = DS_FIELD_R(u8, arg0, 0x21);
        var_r7                                             = var_r5;
        if (var_r9 != 0) {
            DS_FIELD_W(u8, arg0, 0x20, 1);
            var_r8                      = func_0205e80c(0x18, 1, 4);
            if (var_r8 != 0) {
                var_r2 = DS_FIELD_R(s32, arg0, 0x18);
                if (var_r2 != 0) {
                    var_r2 -= 4;
                }
                var_r4 = DS_FIELD_R(s32, arg0, 4);
                var_r8 = func_0203a780(var_r8, var_r4, var_r2);
            }
            func_0202c1a8(DS_FIELD_R(s32, arg0, 4) + 0x5e0, var_r8);
        }
    }
    func_0204a62c(DS_FIELD_R(s32, arg0, 4) + 0x5ce, DS_FIELD_R(s32, arg0, 4));
}
