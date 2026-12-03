/* Converted from lsw2-cpp (func_0206d610) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0206d610(ds_ptr arg0) {
    if ((DS_FIELD_R(u16, arg0, 0x22) != 0) && (DS_FIELD_R(u16, arg0, 0x22) != 3)) {
        DS_FIELD_W(u16, arg0, 0x2A, (u16) (DS_FIELD_R(u16, arg0, 0x2A) - 1));
        if (DS_FIELD_R(u16, arg0, 0x2A) == 0) {
            DS_FIELD_W(u16, arg0, 0x2A, 1U);
            if (DS_FIELD_R(u16, arg0, 0x22) == 1) {
                if ((u32) DS_FIELD_R(u16, arg0, 0x28) < 9U) {
                    DS_FIELD_W(u16, arg0, 0x28, (u16) (DS_FIELD_R(u16, arg0, 0x28) + 1));
                } else {
                    DS_FIELD_W(u16, arg0, 0x22, 3U);
                }
            } else if (DS_FIELD_R(u16, arg0, 0x28) != 0) {
                DS_FIELD_W(u16, arg0, 0x28, (u16) (DS_FIELD_R(u16, arg0, 0x28) - 1));
            } else {
                DS_FIELD_W(u16, arg0, 0x22, 3U);
            }
            func_0206d7cc(arg0, DS_FIELD_R(u16, arg0, 0x28));
        }
        if (DS_FIELD_R(u16, arg0, 0x22) != 3) {
            return;
        }
        func_0206d6cc(arg0);
        if (DS_FIELD_R(u8, arg0, 0x20) == 0) {
            return;
        }
        func_0206d7fc(arg0, 1);
    }
}
