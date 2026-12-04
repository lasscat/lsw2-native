/* Converted from lsw2-cpp (func_02075524) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02075524(ds_ptr a0_va, s32 a1, s32 a2, s32 a3) {
    ds_ptr *a0 = (a0_va != 0u) ? DS_PTR(ds_ptr, a0_va) : NULL;
    func_02074c7c(DS_PTR(ds_ptr, *a0)[a1], a2, a3);
}
