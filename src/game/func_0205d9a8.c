/* Converted from lsw2-cpp (func_0205d9a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205d9a8(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    void *var_r0;
    ds_ptr var_r1;
    ds_ptr var_r4;

    var_r4 = arg2;
    if (var_r4 == NULL) {
        var_r4 = DS_FIELD_R(ds_ptr, arg0, 8);
        if (var_r4 != NULL) {
            var_r4 -= 4;
        }
    }
    var_r1 = arg1;
    if (arg1 != NULL) {
        var_r1 = arg1 + 4;
    }
    if (func_0205d66c(arg0, var_r1) != 0) {
        return;
    }
    var_r0 = DS_FIELD_R(ds_ptr, var_r4, 0x10);
    if (var_r0 != NULL) {
        do {
            var_r4 = var_r0;
            var_r0 = DS_FIELD_R(ds_ptr, var_r0, 0x10);
        } while (var_r0 != NULL);
    }
    DS_FIELD_W(ds_ptr, var_r4, 0x10, arg1);
    DS_FIELD_W(ds_ptr, arg1, 0x14, var_r4);
    DS_FIELD_W(s32, arg1, 8, 0);
    DS_FIELD_W(s32, arg1, 0xC, 0);
}
