/* Converted from lsw2-cpp (func_02066434) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02066434(s32 a0, s32 a1, s32 a2) {
    s32 res = 0;
    s32 base;
    s32 idx;
    s32 count;
    ds_ptr va = (ds_ptr)a1;
    if (a2 != 0) {
        base = DS_FIELD_R(u16, va, 0xa);
        idx  = a2 - base;
        if (idx >= 0) {
            count = (s32)DS_FIELD_R(u16, va, 0xc) - base;
            if (idx <= count) {
                res = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, va, 0x14), (u32)idx);
                return res;
            }
        }
        res = DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, va, 0x14), 1);
    }
    return res;
}
