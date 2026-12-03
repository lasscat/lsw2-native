/* Converted from lsw2-cpp (func_0205910c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205910c(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    s32 var_r0;
    u8 buf[0x1c];

    if (DS_GLOBAL(s32, data_027e02a8) & 0x40) {
        if (DS_GLOBAL(ds_ptr, data_02102900) != NULL) {
            var_r0 = DS_FIELD_R(s32, data_02102900, 4);
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 4) {
            return;
        }
        buf[0] = *arg1;
        func_020b04f0(DS_ADDR(data_0210794c), 0x32, buf, 0xFF);
    } else {
        if (DS_GLOBAL(ds_ptr, data_02102900) != NULL) {
            var_r0 = DS_FIELD_R(s32, data_02102900, 4);
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 4) {
            return;
        }
        func_02060158(DS_ADDR(data_02102900), 0, 0x19, 1, *arg1);
    }
}
