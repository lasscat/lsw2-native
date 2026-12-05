/* Converted from lsw2-cpp (func_020935f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020935f8(ds_ptr arg0, s32 arg1, ds_ptr arg2) {
    u32 bestd;
    s32 best;
    s32 count;
    s32 i;
    ds_ptr arr;
    ds_ptr desc;
    ds_ptr e;
    s32 t0;
    s32 t1;
    s32 t2;
    u32 dist;

    bestd = 0xFFFFFFFF;
    best  = -1;
    desc  = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 0x68), 0x38C), 0x4), 0x34);
    arr   = desc + ((u32)arg1 << 3);
    count = func_02067b18(arr);
    i     = 0;
    while (i < count) {
        e    = func_02067b0c(arr, i);
        t0   = DS_FIELD_R(s16, e, 0) - (DS_FIELD_R(s32, arg2, 0) >> 12);
        t1   = DS_FIELD_R(s16, e, 2) - (DS_FIELD_R(s32, arg2, 4) >> 12);
        t2   = DS_FIELD_R(s16, e, 4) - (DS_FIELD_R(s32, arg2, 8) >> 12);
        dist = (u32) (t0 * t0) + (u32) (t1 * t1) + (u32) (t2 * t2);
        if (dist < bestd) {
            best  = i;
            bestd = dist;
        }
        i++;
    }
    return best;
}
