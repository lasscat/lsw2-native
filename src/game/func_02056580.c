/* Converted from lsw2-cpp (func_02056580) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02056580(s32 arg0, ds_ptr arg1) {
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    if (!(DS_FIELD_R(u16, temp_r0, 0xC) & 3)) {
        return;
    }
    if (DS_FIELD_R(u8, temp_r0, 0x6C4) & 5) {
        return;
    }
    if (DS_FIELD_R(u8, arg1, 2) != 0) {
        func_020049cc(temp_r0, 1);
        return;
    }
    func_02004908(temp_r0, 1);
}
