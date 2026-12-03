/* Converted from lsw2-cpp (func_02004b00) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02004b00(ds_ptr arg0) {
    u8 temp_r1;

    temp_r1 = DS_FIELD_R(u8, arg0, 0x6C4);
    if (temp_r1 & 1) {
        return;
    }
    DS_FIELD_W(u8, arg0, 0x6C4, (u8) (temp_r1 & ~2));
    func_0200c848(arg0, 5);
    if (func_020047d4(arg0) == 0) {
        return;
    }
    func_0200c848(arg0, 4);
}
