/* Converted from lsw2-cpp (func_0204cb34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204cb34(ds_ptr a0_va, ds_ptr a1_va, s32 a2, s32 a3, ...) {
    s32 *a0 = (a0_va != 0u) ? DS_PTR(s32, a0_va) : NULL;
    s32 *a1 = (a1_va != 0u) ? DS_PTR(s32, a1_va) : NULL;
    a0[0]  = a1[0];
    a0[1]  = a1[1];
    a0[2]  = a1[2];
    a0[a2] = *(s32 *) &a3;
}
