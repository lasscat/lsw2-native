/* Converted from lsw2-cpp (func_020465b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020465b0(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe318));
    const s32 value = DS_FIELD_R(s32, arg0, 0x20);
    if (value != 0) {
        func_020b973c(value);
        DS_FIELD_W(s32, arg0, 0x20, 0);
    }
    func_0205e84c(arg0);
    return arg0;
}
