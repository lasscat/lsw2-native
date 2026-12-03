/* Converted from lsw2-cpp (func_02011354) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02011354(ds_ptr a0_va, ds_ptr a1_va) {
    s32 *a0 = (a0_va != 0u) ? DS_PTR(s32, a0_va) : NULL;
    s32 *a1 = (a1_va != 0u) ? DS_PTR(s32, a1_va) : NULL;
    s64 sum;
    s64 t;
    t   = (s64) a1[0] * a1[0] + (s64) a1[1] * a1[1];
    sum = t + (s64) a1[2] * a1[2];
    *a0 = (s32) ((sum + 0x800) >> 12);
}
