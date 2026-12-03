/* Converted from lsw2-cpp (func_0205e3f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e3f4(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 var_r3;
    u32 temp_lr;
    u32 var_r4;
    void *var_r5;
    void *var_r6;

    temp_lr = arg2 - 1;
    var_r5  = DS_FIELD_R(ds_ptr, (arg0 + (arg1 * 4)), 0x24);
    var_r4  = 0;
    if (temp_lr != 0) {
        var_r6 = var_r5;
        do {
            var_r3 = var_r5 + ((var_r4 + 1) * 0x18);
            if (var_r3 != 0) {
                var_r3 += 4;
            }
            var_r4 += 1;
            DS_FIELD_W(s32, var_r6, 8, var_r3);
            var_r6 += 0x18;
        } while (var_r4 < temp_lr);
    }
    DS_FIELD_W(ds_ptr, ((arg2 * 0x18) + (s32) var_r5), -0x10, (void *) DS_FIELD_R(ds_ptr, arg0, 0x18));
    if (var_r5 != NULL) {
        var_r5 += 4;
    }
    DS_FIELD_W(ds_ptr, arg0, 0x18, var_r5);
    DS_FIELD_W(u16, arg0, 0x1E, (u16) (DS_FIELD_R(u16, arg0, 0x1E) + arg2));
}
