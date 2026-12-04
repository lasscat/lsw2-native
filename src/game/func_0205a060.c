/* Converted from lsw2-cpp (func_0205a060) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

extern s32 (*NNS_GfdDefaultFuncAllocTexVram)(s32, s32, s32);

void func_0205a060(ds_ptr arg0) {
    s32 temp_r0;
    s32 temp_r0_2;

    temp_r0 = func_0205a348(arg0);
    if (DS_FIELD_R(u8, arg0, 9) != 0) {
        return;
    }
    if (temp_r0 == 0) {
        return;
    }
    temp_r0_2                    = NNS_GfdDefaultFuncAllocTexVram(temp_r0, 0, 0);
    DS_FIELD_W(s32, arg0, 0x10, temp_r0_2);
    if (temp_r0_2 == 0) {
        return;
    }
    DS_FIELD_W(u8, arg0, 9, 1U);
    func_0205a0bc(arg0, 0);
}
