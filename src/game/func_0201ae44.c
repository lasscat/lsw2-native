/* Converted from lsw2-cpp (func_0201ae44) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201ae44(ds_ptr arg0, s32 arg1) {
    s32 temp_r4;
    s32 var_r1;
    (void)arg1;

    temp_r4 = DS_FIELD_R(s32, arg0, 8);
    if (temp_r4 & 0x10) {
        if (temp_r4 & 0x400) {
            if (!(temp_r4 & 0x80000)) {
                func_02060e38(arg0);
            }
        } else if (temp_r4 & 0x80000) {
            func_02060e50(arg0);
        }
    }
    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        var_r1 = 0;
    } else if (DS_FIELD_R(s32, arg0, 8) & 0x80000000) {
        var_r1 = 0;
    } else {
        var_r1 = 1;
    }
    if (!(DS_GLOBAL(s32, data_027e02a8) & (0x10 << var_r1))) {
        if (temp_r4 & 0x400) {
            if (!(temp_r4 & 0x40000)) {
                if ((temp_r4 & 8) && (DS_FIELD_R(u8, arg0, 0x18) != 0)) {
                    func_0201af8c(arg0);
                }
                if (DS_FIELD_R(u16, arg0, 0x3E) != 0) {
                    func_0201aa38(arg0);
                }
                DS_FIELD_W(s32, arg0, 0x64, (s32) (DS_FIELD_R(s32, arg0, 0x64) + DS_FIELD_R(s32, arg0, 0x6C)));
                DS_FIELD_W(s32, arg0, 0x68, (s32) (DS_FIELD_R(s32, arg0, 0x68) + DS_FIELD_R(s32, arg0, 0x70)));
                DS_FIELD_W(s32, arg0, 0x54, (s32) (DS_FIELD_R(s32, arg0, 0x4C) + DS_FIELD_R(s32, arg0, 0x64)));
                DS_FIELD_W(s32, arg0, 0x58, (s32) (DS_FIELD_R(s32, arg0, 0x50) + DS_FIELD_R(s32, arg0, 0x68)));
                DS_FIELD_W(s32, arg0, 0x4C, (s32) DS_FIELD_R(s32, arg0, 0x54));
                DS_FIELD_W(s32, arg0, 0x50, (s32) DS_FIELD_R(s32, arg0, 0x58));
            }
        } else {
            DS_FIELD_W(s32, arg0, 0x54, (s32) DS_FIELD_R(s32, arg0, 0x4C));
            DS_FIELD_W(s32, arg0, 0x58, (s32) DS_FIELD_R(s32, arg0, 0x50));
        }
    } else {
        DS_FIELD_W(s32, arg0, 0x54, (s32) DS_FIELD_R(s32, arg0, 0x4C));
        DS_FIELD_W(s32, arg0, 0x58, (s32) DS_FIELD_R(s32, arg0, 0x50));
    }
    if (temp_r4 & 0x400000) {
        return;
    }
    if (DS_FIELD_R(u16, arg0, 0x42) == 0xFFFF) {
        return;
    }
    func_0201b48c(arg0);
}
