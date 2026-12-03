/* Converted from lsw2-cpp (func_02039eec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02039eec(ds_ptr o_va, ds_ptr a_va, ds_ptr b_va) {
    s32 *o = (o_va != 0u) ? DS_PTR(s32, o_va) : NULL;
    s32 *a = (a_va != 0u) ? DS_PTR(s32, a_va) : NULL;
    s32 *b = (b_va != 0u) ? DS_PTR(s32, b_va) : NULL;
    s32 v2, v1, v0;
    v2   = (s32) (((s64) a[0] * b[1] - (s64) a[1] * b[0] + (1 << (func_0201aaec() - 1))) >> func_0201aaec());
    v1   = (s32) (((s64) a[2] * b[0] - (s64) a[0] * b[2] + (1 << (func_0201aaec() - 1))) >> func_0201aaec());
    v0   = (s32) (((s64) a[1] * b[2] - (s64) a[2] * b[1] + (1 << (func_0201aaec() - 1))) >> func_0201aaec());
    o[0] = v0;
    o[1] = v1;
    o[2] = v2;
}
