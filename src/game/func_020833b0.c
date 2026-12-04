/* Converted from lsw2-cpp (func_020833b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020833b0(ds_ptr arg0, s32 arg1) {
    s32 temp_r0;
    u16 var_r1;

    temp_r0 = (s32)func_02083340(arg0, arg1);
    var_r1 = DS_FIELD_R(u16, DS_ADDR(data_020f6ba8), (u32)(temp_r0 * 0x24));
    if (temp_r0 == 0x14) {
        var_r1 = 0x263u;
    } else if (temp_r0 == 0x1B) {
        var_r1 = 0x264u;
    }
    return (s32)var_r1;
}
