/* Converted from lsw2-cpp (func_02048984) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02048984(ds_ptr arg0) {
    ds_ptr temp_r4;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe3cc));
    temp_r4 = DS_FIELD_R(ds_ptr, arg0, 0x34);
    if (temp_r4 != 0) {
        func_0204a0c4(temp_r4);
        func_0205e84c((s32)temp_r4);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x34, 0);
    func_0202f9f4(arg0);
    func_0205e84c((s32)arg0);
    return arg0;
}
