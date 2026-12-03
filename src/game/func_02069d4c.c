/* Converted from lsw2-cpp (func_02069d4c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_02069d4c(ds_ptr arg0, s32 arg1) {
    void *temp_r2;
    void *temp_r2_2;

    func_02086184(DS_ADDR(data_02104d90));
    if (func_02085fb8(DS_ADDR(data_02104d90), arg1) == 0) {
        return 0;
    }
    temp_r2                         = DS_FIELD_R(ds_ptr, arg0, 4);
    DS_FIELD_W(s32, temp_r2, 0x20, (s32) (DS_FIELD_R(s32, temp_r2, 0x20) | 4));
    temp_r2_2                       = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, arg0, 4), 0x24);
    DS_FIELD_W(u16, temp_r2_2, 8, (u16) (DS_FIELD_R(u16, temp_r2_2, 8) | 1));
    return 1;
}
