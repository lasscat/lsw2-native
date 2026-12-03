/* Converted from lsw2-cpp (func_0205df2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205df2c(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    *arg0 = DS_ADDR(data_020fe6a0);
    func_0205df94();
    return arg0;
}
