/* Converted from lsw2-cpp (func_020658e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020658e4(ds_ptr arg0, ds_ptr arg1_va, s32 arg2) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    ds_ptr var_r5 = 0;
    s32 var_r6 = 0;
    u8 var_r2;

    while ((var_r2 = *arg1) != 0 && var_r6 <= arg2) {
        if (var_r2 == 0xA) {
            var_r5 = ds_host_to_va(arg1);
            break;
        }
        if (var_r2 == 0x40) {
            arg1++;
            var_r6 += func_02065840(arg0, (u32)DS_ADDR(data_021046fc) + ((u32)(*arg1 - 0x31) << 6));
        } else {
            if (var_r2 == 0x20 || var_r2 == 0x2D) {
                var_r5 = ds_host_to_va(arg1);
            }
            var_r6 += func_02066434(arg0, DS_FIELD_R(s32, arg0, 4), var_r2);
        }
        arg1++;
    }
    if (var_r2 == 0 && var_r6 <= arg2) {
        var_r5 = ds_host_to_va(arg1);
    }
    return var_r5;
}
