/* Converted from lsw2-cpp (func_0201000c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0201000c(ds_ptr arg0) {
    s32 temp_r4;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fcf78));
    temp_r4                        = DS_FIELD_R(s32, arg0, 0x190);
    if (temp_r4 != 0) {
        func_0205c368(temp_r4);
        func_0205e84c(temp_r4);
    }
    func_0209f494(arg0 + 0xD4);
    func_02017b54(arg0);
    return arg0;
}
