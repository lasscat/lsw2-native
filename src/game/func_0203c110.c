/* Converted from lsw2-cpp (func_0203c110) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0203c110(ds_ptr arg0) {
    void *temp_r0;
    void *temp_r1;
    void *temp_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fe1b0));
    DS_FIELD_W(s32, DS_FIELD_R(ds_ptr, arg0, 4), 0x690, 0);
    temp_r0                                              = DS_FIELD_R(ds_ptr, arg0, 0x10);
    if (temp_r0 != NULL) {
        temp_r1 = DS_FIELD_R(ds_ptr, temp_r0, 4);
        if (temp_r1 != NULL) {
            if (temp_r1 != NULL) {
                DS_FIELD_W(s8, temp_r1, 0x5D6, 0);
                temp_r2                         = DS_FIELD_R(ds_ptr, temp_r0, 4);
                DS_FIELD_W(s32, temp_r2, 8, DS_FIELD_R(s32, temp_r2, 8) | 0x20);
            }
            DS_FIELD_W(ds_ptr, temp_r0, 4, NULL);
        }
        func_0205e84c(temp_r0);
    }
    func_0205e84c(arg0);
    return arg0;
}
