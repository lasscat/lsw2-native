/* Converted from lsw2-cpp (func_02038654) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02038654(ds_ptr arg0) {
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe090));
    if (DS_FIELD_R(u8, arg0, 0x19) == 0) {
        func_02038aa8(arg0);
    }
    const ds_ptr result = DS_FIELD_R(ds_ptr, arg0, 0x14);
    if (result != 0) {
        func_020b973c(result);
        DS_FIELD_W(s32, arg0, 0x14, 0);
    }
    func_0205e84c(arg0);
    return arg0;
}
