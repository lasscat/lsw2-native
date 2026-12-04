/* Converted from lsw2-cpp (func_0202c500) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0202c500(ds_ptr arg0, s32 arg1) {
    ds_ptr temp_r1;
    ds_ptr var_r2;
    ds_ptr var_r3;
    ds_ptr var_r0;
    ds_ptr temp_r0;

    temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x24);
    if (arg1 == 7) {
        if (temp_r0 != 0u) {
            var_r2 = DS_FIELD_R(ds_ptr, temp_r0, 0xC);
            if (var_r2 != 0u) {
                var_r3  = DS_FIELD_R(ds_ptr, var_r2, 0);
                temp_r1 = temp_r0 + 0xCu;
                if (var_r3 != temp_r1) {
                    do {
                        var_r2 = var_r3 + 4u;
                        var_r3 = DS_FIELD_R(ds_ptr, var_r3, 4);
                    } while (var_r3 != temp_r1);
                }
                DS_FIELD_W(ds_ptr, var_r2, 0, DS_FIELD_R(ds_ptr, temp_r0, 0x10));
            }
            func_0205e84c((s32) temp_r0);
        }
        DS_FIELD_W(ds_ptr, arg0, 0x24, 0u);
        return;
    }
    if (temp_r0 != 0u) {
        func_0202cf2c(temp_r0, (s8) arg1);
        return;
    }
    var_r0 = func_0205e80c(0x14u, 1u, 4);
    if (var_r0 != 0u) {
        var_r0 = func_0202ceec(var_r0, arg1);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x24, var_r0);
}
