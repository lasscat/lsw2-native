/* Converted from lsw2-cpp (func_0205e204) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0205e204(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    *arg0 = DS_ADDR(data_020fe6c0);
    func_0205e234();
    func_0205df74(arg0);
    func_0205e84c(arg0);
    return arg0;
}
