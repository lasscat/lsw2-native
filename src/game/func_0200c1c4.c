/* Converted from lsw2-cpp (func_0200c1c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0200c1c4(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    u32 var_r5;
    s32 **var_r6;
    void **temp_r0;

    var_r5 = 0;
    var_r6 = arg0;
    *arg0  = DS_ADDR(data_020fce50);
    do {
        temp_r0 = DS_FIELD_R(ds_ptr, var_r6, 0x1D0);
        if (temp_r0 != NULL) {
            if (temp_r0 != NULL) {
                DS_FIELD_R(ds_ptr, *temp_r0, 4)(temp_r0);
            }
            DS_FIELD_W(ds_ptr, var_r6, 0x1D0, NULL);
        }
        var_r5 += 1;
        var_r6 = (s32 **) ((u8 *) var_r6 + 0x28);
    } while (var_r5 < 0xCU);
    func_020100a4(arg0);
    func_0205e84c(arg0);
    return arg0;
}
