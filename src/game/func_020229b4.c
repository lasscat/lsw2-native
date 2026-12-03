/* Converted from lsw2-cpp (func_020229b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020229b4(ds_ptr arg0, s32 arg1) {
    u16 temp_r3;

    temp_r3 = DS_FIELD_R(u16, arg0, 0x212);
    if ((temp_r3 != 0x54) && (temp_r3 != 0x15D)) {
        if (DS_FIELD_R(s32, arg0, 0x194) != 0x600) {
            DS_FIELD_W(s8, arg0, 0x216, 1);
            return;
        }
        func_0201214c(arg0, arg1);
        return;
    }
    func_0201214c(arg0, arg1);
}
