/* Converted from lsw2-cpp (func_0202bdec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr);

void func_0202bdec(ds_ptr arg0) {
    DS_VCALL(arg0, 0x8, callback_fn, arg0);
}
