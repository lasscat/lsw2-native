/* Converted from lsw2-cpp (func_020abbec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr, s32);

void func_020abbec(ds_ptr arg0, s32 arg1) {
    DS_VCALL(arg0, 0x8, callback_fn, arg0, arg1);
}
