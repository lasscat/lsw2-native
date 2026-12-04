/* Converted from lsw2-cpp (func_020659ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020659ec(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, ds_ptr arg6, s32 arg7) {
    s32 sp10;
    s32 *sp10p;
    s32 var_r1;
    s32 var_r8;

    sp10p  = &sp10;
    sp10   = 0x7FFFFFFF;
    var_r1 = arg1;
    var_r8 = arg3;
    while ((DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, arg6, 0), 0) != 0) && (arg5 >= (s32) DS_FIELD_R(s32, arg0, 0x18))) {
        var_r1 = func_02065af8(arg0, var_r1, arg2, var_r8, arg4, arg6, arg7, ds_host_to_va(sp10p));
        var_r8 += DS_FIELD_R(s32, arg0, 0x18);
        arg5 -= DS_FIELD_R(s32, arg0, 0x18);
    }
    return var_r1;
}
