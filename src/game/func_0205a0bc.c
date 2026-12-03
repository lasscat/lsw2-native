/* Converted from lsw2-cpp (func_0205a0bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205a0bc(ds_ptr arg0, s32 arg1) {
    s32 var_r4;
    u32 temp_r5;

    if (DS_FIELD_R(u8, arg0, 9) == 0) {
        return;
    }
    var_r4 = DS_FIELD_R(s32, arg0, 0);
    if (arg1 != 0) {
        var_r4 += arg1 * func_0205a348(arg0);
    }
    temp_r5 = (u32) (DS_FIELD_R(s32, arg0, 0x10) << 0x10) >> 0xD;
    NNS_GfdRegisterNewVramTransferTask(0, temp_r5, var_r4, func_0205a348(arg0));
}
