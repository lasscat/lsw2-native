/* Converted from lsw2-cpp (func_02072cd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef void (*callback_fn)(ds_ptr);

void func_02072cd0(void) {
    ds_ptr obj = DS_GLOBAL(ds_ptr, data_0210b348);
    DS_VCALL(obj, 0x20, callback_fn, obj);
    func_02072bc8();
}
