/* Converted from lsw2-cpp (func_02055e98) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055e98(s32 arg0, s32 arg1, s32 arg2) {
    ds_ptr fn_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ed928), ((u32)arg0 << 2));

    if (fn_va == 0) {
        return;
    }
    DS_ICALL(fn_va, void (*)(s32, s32), arg1, arg2);
}
