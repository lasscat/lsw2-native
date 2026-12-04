/* Converted from lsw2-cpp (func_0202daac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0202daac(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    ds_ptr temp_r0;
    ds_ptr var_r7;

    temp_r0 = func_0205e80c(0x60u, 1u, 4);
    var_r7  = temp_r0;
    if (var_r7 != 0u) {
        var_r7 = func_0203b698(temp_r0, arg0, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    func_0202c1a8((s32) ((u32) arg0 + 0x5E0u), (s32) var_r7);
    return (s32) var_r7;
}
