/* Converted from lsw2-cpp (func_02007f24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02007f24(ds_ptr arg0_va, s32 arg1, s32 arg2) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    *arg0 = 0;
    _dmul(0, 0x40B00000, arg1, arg2);
    *arg0 = _dfix();
}
