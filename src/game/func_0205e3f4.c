/* Converted from lsw2-cpp (func_0205e3f4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e3f4(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr var_r3;
    u32 temp_lr;
    u32 var_r4;
    ds_ptr var_r5;
    ds_ptr var_r6;

    temp_lr = (u32)arg2 - 1u;
    var_r5 = DS_FIELD_R(ds_ptr, (ds_ptr)((u32)arg0 + (u32)arg1 * 4u), 0x24);
    var_r4 = 0;
    if (temp_lr != 0) {
        var_r6 = var_r5;
        do {
            var_r3 = (ds_ptr)((u32)var_r5 + (var_r4 + 1u) * 0x18u);
            if (var_r3 != 0) {
                var_r3 = (ds_ptr)((u32)var_r3 + 4u);
            }
            var_r4 += 1;
            DS_FIELD_W(ds_ptr, var_r6, 8, var_r3);
            var_r6 = (ds_ptr)((u32)var_r6 + 0x18u);
        } while (var_r4 < temp_lr);
    }
    DS_FIELD_W(ds_ptr, (ds_ptr)((u32)arg2 * 0x18u + (u32)var_r5), -0x10,
               DS_FIELD_R(ds_ptr, arg0, 0x18));
    if (var_r5 != 0) {
        var_r5 = (ds_ptr)((u32)var_r5 + 4u);
    }
    DS_FIELD_W(ds_ptr, arg0, 0x18, var_r5);
    DS_FIELD_W(u16, arg0, 0x1E, (u16)(DS_FIELD_R(u16, arg0, 0x1E) + arg2));
}
