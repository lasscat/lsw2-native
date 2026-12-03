/* Converted from lsw2-cpp (func_02019af8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02019af8(ds_ptr arg0) {
    s32 temp_r4;
    s32 temp_r4_2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd0a0));
    temp_r4                        = DS_FIELD_R(s32, arg0, 0xD4);
    if (temp_r4 != 0) {
        func_0205a044(temp_r4);
        func_0205e84c(temp_r4);
    }
    temp_r4_2 = DS_FIELD_R(s32, arg0, 0xD8);
    if (temp_r4_2 != 0) {
        func_0205a99c(temp_r4_2);
        func_0205e84c(temp_r4_2);
    }
    func_02017b54(arg0);
    return arg0;
}
