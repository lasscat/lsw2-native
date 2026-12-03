/* Converted from lsw2-cpp (func_0202526c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202526c(ds_ptr arg0, s32 arg1) {
    func_02011384();
    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fda18));
    DS_FIELD_W(s32, arg0, 0x21C, 0);
    DS_FIELD_W(s8, arg0, 0x1BC, 0);
    if (arg1 != 0x161) {
        func_0202532c(arg0);
    }
    return arg0;
}
