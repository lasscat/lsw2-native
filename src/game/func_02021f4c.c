/* Converted from lsw2-cpp (func_02021f4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr);

void func_02021f4c(ds_ptr arg0) {
    DS_VCALL(arg0, 0x40, callback_fn, arg0);
}
