/* Converted from lsw2-cpp (func_02065a78) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02065a78(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, ds_ptr arg5_va, s32 arg6) {
    ds_ptr arg5 = arg5_va;
    s32 sp10;
    s32 var_r1;
    s32 var_r8;

    var_r1 = arg1;
    sp10   = 0x7FFFFFFF;
    var_r8 = arg3;
    if (DS_FIELD_R(u8, arg5, 0) != 0) {
        do {
            var_r1 = func_02065af8(arg0, var_r1, arg2, var_r8, arg4, ds_host_to_va(&arg5), arg6, ds_host_to_va(&sp10));
            var_r8 += DS_FIELD_R(s32, arg0, 0x18);
        } while (DS_FIELD_R(u8, arg5, 0) != 0);
    }
    return var_r1;
}
