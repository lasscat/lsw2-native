/* Converted from lsw2-cpp (func_0205d454) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d454(s32 arg0, s32 arg1) {
    ds_ptr temp_r0;

    temp_r0  = func_0205e018(DS_FIELD_R(s32, arg0, 0x10));
    DS_FIELD_W(s32, temp_r0, 0, arg1);
    func_0205d5e0(arg0, (s32) temp_r0);
    DS_FIELD_W(u16, arg0, 0xC, (u16) (DS_FIELD_R(u16, arg0, 0xC) + 1));
}
