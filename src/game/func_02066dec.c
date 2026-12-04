/* Converted from lsw2-cpp (func_02066dec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02066dec(s32 arg0, ds_ptr arg1_va) {
    u32 *arg1 = (arg1_va != 0u) ? DS_PTR(u32, arg1_va) : NULL;
    s32 temp_r0;

    temp_r0 = func_0205e818((u32) *arg1 >> 8, 3, 4);
    func_02059efc(arg1_va, temp_r0);
    return temp_r0;
}
