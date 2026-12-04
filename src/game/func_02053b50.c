/* Converted from lsw2-cpp (func_02053b50) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02053b50(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 var_r4;
    u32 var_r0;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        var_r4 = 0;
    } else {
        var_r4 = *arg0;
    }
    var_r0 = (u32)DS_FIELD_R(u16, func_020531d8(arg0_va), 0x0);
    return (s32)(((u32)var_r4 << 0x15) + 0x06000000u + (((var_r0 << 0x1A) >> 0x1C) << 0xE));
}
