/* Converted from lsw2-cpp (func_020b352c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020b352c(ds_ptr arg0) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;

    if (DS_FIELD_R(u8, arg0, 4) != 0) {
        temp_r0 = DS_FIELD_R(s32, arg0, 8);
        if (temp_r0 != 0) {
            DS_FIELD_W(s32, arg0, 8, (s32) (temp_r0 - 1));
        }
        temp_r0_2 = DS_FIELD_R(s32, arg0, 0xC);
        if (temp_r0_2 != 0) {
            temp_r0_3                   = temp_r0_2 - 1;
            DS_FIELD_W(s32, arg0, 0xC, temp_r0_3);
            if (temp_r0_3 == 0) {
                temp_r0_4 = DS_FIELD_R(u8, arg0, 0x11);
                switch (temp_r0_4) {                /* irregular */
                    case 0:
                        func_020b37c0(arg0, DS_FIELD_R(u8, arg0, 0x10));
                        if (DS_FIELD_R(u8, arg0, 0x12) == DS_FIELD_R(u8, arg0, 0x16)) {
                            func_020b3998(arg0, DS_FIELD_R(u8, arg0, 0x10));
                        } else {
                            DS_FIELD_W(u8, arg0, 0x11, 1U);
                            if (DS_FIELD_R(u8, arg0, 0x16) == 0x1D) {
                                DS_FIELD_W(s32, arg0, 0xC, 0);
                            } else {
                                func_020b90b0(0, DS_FIELD_R(u8, DS_ADDR(data_02104364), 0xA), 0U, DS_FIELD_R(u8, arg0, 0x14));
                                DS_FIELD_W(s32, arg0, 0xC, _s32_div_f(0x5A, DS_FIELD_R(u8, arg0, 0x14)));
                            }
                        }
                        break;
                    case 1:
                        DS_FIELD_W(u8, arg0, 0x11, 2U);
                        func_020b3998(arg0, DS_FIELD_R(u8, arg0, 0x10));
                        if (DS_FIELD_R(u8, arg0, 0x16) != 0x1D) {
                            func_020b90b0(0, 0U, DS_FIELD_R(u8, DS_ADDR(data_02104364), 0xA), DS_FIELD_R(u8, arg0, 0x14));
                        }
                        DS_FIELD_W(s32, arg0, 0xC, 0x32);
                        break;
                    case 2:
                        DS_FIELD_W(u8, arg0, 0x11, 0U);
                        DS_FIELD_W(s32, arg0, 8, 0xA);
                        break;
                }
            }
        }
        if ((DS_FIELD_R(s32, arg0, 0xC) == 0) && !(DS_GLOBAL(s32, data_027e02a8) & (1 << DS_GLOBAL(s32, data_027e02a4)))) {
            if (DS_FIELD_R(u8, arg0, 0x3F) != 0) {
                func_020b3770(arg0, 6U);
            } else if (DS_FIELD_R(u8, arg0, 0x3E) != 0) {
                func_020b3770(arg0, 5U);
            } else if (DS_FIELD_R(s32, arg0, 0x34) != 0) {
                func_020b3770(arg0, 3U);
            } else if (DS_FIELD_R(u8, arg0, 0x38) != 0) {
                func_020b3770(arg0, DS_FIELD_R(u8, arg0, 0x39));
            } else {
                func_020b3770(arg0, 0U);
            }
        }
    }
    temp_r0_5 = DS_FIELD_R(u8, arg0, 0x38);
    if (temp_r0_5 != 0) {
        DS_FIELD_W(u8, arg0, 0x38, (u8) (temp_r0_5 - 1));
    }
    DS_FIELD_W(s32, arg0, 0x34, 0);
}
