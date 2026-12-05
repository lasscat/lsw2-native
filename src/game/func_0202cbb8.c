/* Converted from lsw2-cpp (func_0202cbb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr);

void func_0202cbb8(ds_ptr arg0) {
    DS_VCALL(arg0, 0xC, callback_fn, arg0);
}
