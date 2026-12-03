/* Converted from lsw2-cpp (func_0209bd50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209bd50(s32 arg0, s32 arg1) {
    s32 temp_r0;

    DS_FIELD_W(s8, arg0, 0x41, (s8) arg1);
    temp_r0                     = DS_FIELD_R(s32, arg0, 0x10);
    if ((temp_r0 != 0) && (arg1 != -1)) {
        func_0209d020(temp_r0, (s32) (u8) arg1);
    }
}
