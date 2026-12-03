/* Converted from lsw2-cpp (func_0201cba8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201cba8(ds_ptr arg0, s32 arg1, s32 arg2, s8 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    func_0200bd6c(arg0, arg1, arg2, 0x276, arg8);
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd1d0));
    DS_FIELD_W(s8, arg0, 0x1D1, (s8) arg4);
    DS_FIELD_W(s8, arg0, 0x1D2, arg3);
    DS_FIELD_W(s8, arg0, 0x1D3, (s8) arg5);
    DS_FIELD_W(s8, arg0, 0x1D4, (s8) arg6);
    DS_FIELD_W(s8, arg0, 0x1D5, (s8) arg7);
    return arg0;
}
