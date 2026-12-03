/* Converted from lsw2-cpp (func_0204d2a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0204d2a4(ds_ptr arg0_va, ds_ptr arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    *arg0 = DS_FIELD_R(s32, arg1, 8) + DS_FIELD_R(s32, arg1, 0x28);
}
