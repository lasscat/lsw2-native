/* Converted from lsw2-cpp (func_0205d8a4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr, s32, s32);

void func_0205d8a4(ds_ptr arg0, s32 arg1) {
    DS_VCALL(arg0, 0x30, callback_fn, arg0, arg1, 0);
}
