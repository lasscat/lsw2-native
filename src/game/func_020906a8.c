/* Converted from lsw2-cpp (func_020906a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020906a8(ds_ptr arg0, ds_ptr arg1, s32 arg2, s32 arg3) {
    ds_ptr o;
    ds_ptr t;
    s32 a, b, c;

    o = arg0;
    t = (ds_ptr)func_02067b0c(
            DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg1, 0x38C), 4), 0x34)
                + ((u32)arg2 << 3),
            arg3);
    c = (s32)DS_FIELD_R(s16, t, 4) << 0xC;
    b = (s32)DS_FIELD_R(s16, t, 2) << 0xC;
    a = (s32)DS_FIELD_R(s16, t, 0) << 0xC;
    DS_FIELD_W(u32, o, 0, (u32)a);
    DS_FIELD_W(u32, o, 4, (u32)b);
    DS_FIELD_W(u32, o, 8, (u32)c);
}
