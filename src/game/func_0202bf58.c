/* Converted from lsw2-cpp (func_0202bf58) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202bf58(ds_ptr arg0) {
    void *temp_r0;
    void **temp_r0_2;
    void *temp_r1;
    void **var_r2;
    void *var_r3;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fdc0c));
    func_0205e84c(DS_FIELD_R(s32, arg0, 0x1C));
    DS_FIELD_W(s32, arg0, 0x1C, 0);
    temp_r0                      = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (temp_r0 != NULL) {
        var_r2 = DS_FIELD_R(ds_ptr, temp_r0, 0xC);
        if (var_r2 != NULL) {
            var_r3  = *var_r2;
            temp_r1 = temp_r0 + 0xC;
            if (var_r3 != temp_r1) {
                do {
                    var_r2 = var_r3 + 4;
                    var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
                } while (var_r3 != temp_r1);
            }
            *var_r2 = DS_FIELD_R(ds_ptr, temp_r0, 0x10);
        }
        func_0205e84c(temp_r0);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x24, NULL);
    temp_r0_2                      = DS_FIELD_R(ds_ptr, arg0, 0x18);
    if (temp_r0_2 != NULL) {
        DS_FIELD_R(ds_ptr, *temp_r0_2, 4)(temp_r0_2);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x18, NULL);
    func_0202c354(arg0);
    func_0205d874(arg0);
    func_0205e84c(arg0);
    return arg0;
}
