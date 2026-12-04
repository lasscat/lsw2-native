/* Converted from lsw2-cpp (func_02090730) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02090730(ds_ptr arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    ds_ptr base = (u32)(arg0 + 0x3e8);
    ds_ptr p    = (u32)(base + ((u32)arg1 << 3));

    *DS_PTR(s32, p) = arg2;
    DS_FIELD_W(u8, p, 5, (u8)arg3);
    DS_FIELD_W(u8, p, 6, (u8)arg4);
    DS_FIELD_W(u8, p, 7, (u8)arg5);
    DS_FIELD_W(u8, p, 4, 1);
    return 1;
}
