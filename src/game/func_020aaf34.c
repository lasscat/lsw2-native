/* Converted from lsw2-cpp (func_020aaf34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020aaf34(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    if (*arg0 != 0) {
        func_020ab1a8(arg0_va);
    }
    return arg0_va;
}
