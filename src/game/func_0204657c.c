/* Converted from lsw2-cpp (func_0204657c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0204657c(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe318));
    const ds_ptr result = DS_FIELD_R(ds_ptr, arg0, 0x20);
    if (result != 0) {
        func_020b973c(result);
        DS_FIELD_W(s32, arg0, 0x20, 0);
    }
    return arg0;
}
