/* Converted from lsw2-cpp (func_02095f6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02095f6c(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    const s32 value = *arg0;
    if (value != 0) {
        func_0205e860(value);
    }
    *arg0 = 0;
}
