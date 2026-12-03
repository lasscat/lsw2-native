/* Converted from lsw2-cpp (func_0202e644) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202e644(s32 arg0) {
    s32 sp24[3];
    s32 spC[6];
    s32 temp_r0;

    func_02018278(sp24, arg0, func_0202cb44(arg0 + 0x5E0), 0x46, 0x46, 0xF, 0x28);
    func_0201812c(arg0, sp24, 0);
    func_020370ec(spC);
    DS_FIELD_W(s16, spC, 0, 0x1D);
    if (func_02062b3c(0x32) != 0) {
        DS_FIELD_W(s16, spC, 0, 0x1E);
    }
    DS_FIELD_W(s8, spC, 0xC, 0);
    DS_FIELD_W(s8, spC, 0xE, 1);
    DS_FIELD_W(s8, spC, 0xD, 0);
    temp_r0                   = func_0205e80c(0x28, 3, 4);
    if (temp_r0 == 0) {
        return;
    }
    func_02037128(temp_r0, arg0, spC);
}
