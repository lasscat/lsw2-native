/* Converted from lsw2-cpp (func_02067b48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02067b48(ds_ptr arg0_va, s32 arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    return *arg0 + (arg1 * 0x10);
}
