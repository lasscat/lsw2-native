/* Converted from lsw2-cpp (func_02053b14) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02053b14(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 var_r4;
    ds_ptr ret_va;
    u32 var_r0;

    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        var_r4 = 0;
    } else {
        var_r4 = *arg0;
    }
    ret_va = func_020531d8(arg0_va);
    var_r0 = ((u32)DS_FIELD_R(u16, ret_va, 0x0) << 0x13) >> 0x1B;
    return (s32)(((u32)var_r4 << 0x15) + 0x06000000u + (var_r0 << 0xB));
}
