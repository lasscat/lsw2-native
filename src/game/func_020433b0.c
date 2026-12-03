/* Converted from lsw2-cpp (func_020433b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020433b0(ds_ptr arg0) {
    void *temp_r4;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe264));
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x690, 0);
    temp_r4                                              = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (temp_r4 != NULL) {
        func_020bc190(temp_r4 + 0x34);
        if (DS_FIELD_R(u16, temp_r4, 0x2C) != 0xFFFF) {
            func_0205ab6c(DS_FIELD_R(u16, temp_r4, 0x2C));
            DS_FIELD_W(u16, temp_r4, 0x2C, 0xFFFFU);
            DS_FIELD_W(s32, temp_r4, 0x30, 0);
        }
        if (DS_FIELD_R(u16, temp_r4, 0x24) != 0xFFFF) {
            func_0205ab6c(DS_FIELD_R(u16, temp_r4, 0x24));
            DS_FIELD_W(u16, temp_r4, 0x24, 0xFFFFU);
            DS_FIELD_W(s32, temp_r4, 0x28, 0);
        }
        func_0205e84c(temp_r4);
    }
    func_0205e84c(arg0);
    return arg0;
}
