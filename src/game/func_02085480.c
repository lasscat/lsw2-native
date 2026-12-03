/* Converted from lsw2-cpp (func_02085480) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02085480(ds_ptr arg0) {
    void **temp_r0;
    void **temp_r0_2;
    void **temp_r0_3;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff3e0));
    temp_r0                        = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0, 4)(temp_r0);
    }
    temp_r0_2 = DS_FIELD_R(ds_ptr, arg0, 0x28);
    if (temp_r0_2 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0_2, 4)(temp_r0_2);
    }
    temp_r0_3 = DS_FIELD_R(ds_ptr, arg0, 0x2C);
    if (temp_r0_3 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0_3, 4)(temp_r0_3);
    }
    func_020e47fc(arg0 + 0x30, 8, 0xC, DS_ADDR(func_0206afa4));
    func_0205e84c(arg0);
    return arg0;
}
