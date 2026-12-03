/* Converted from lsw2-cpp (func_02018a6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02018a6c(ds_ptr arg0) {
    void *temp_r2;
    void *temp_r2_2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd060));
    temp_r2                        = DS_FIELD_R(ds_ptr, arg0, 0x1C8);
    if (temp_r2 != NULL) {
        DS_FIELD_W(u8, temp_r2, 8, (u8) (DS_FIELD_R(u8, temp_r2, 8) + 1));
        DS_FIELD_W(ds_ptr, arg0, 0x1C8, NULL);
    }
    temp_r2_2 = DS_FIELD_R(ds_ptr, arg0, 0x1CC);
    if (temp_r2_2 != NULL) {
        DS_FIELD_W(u8, temp_r2_2, 8, (u8) (DS_FIELD_R(u8, temp_r2_2, 8) + 1));
        DS_FIELD_W(ds_ptr, arg0, 0x1CC, NULL);
    }
    func_020100a4(arg0);
    func_0205e84c(arg0);
    return arg0;
}
