/* Converted from lsw2-cpp (func_0200c1c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0200c1c4(ds_ptr arg0_va) {
    u32 var_r5;
    ds_ptr var_r6;
    ds_ptr temp_r0;
    ds_ptr fn;

    var_r5 = 0;
    var_r6 = arg0_va;
    DS_FIELD_W(ds_ptr, arg0_va, 0, DS_ADDR(data_020fce50));
    do {
        temp_r0 = DS_FIELD_R(ds_ptr, var_r6, 0x1D0);
        if (temp_r0 != 0) {
            fn = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, temp_r0, 0), 4);
            DS_ICALL(fn, void (*)(ds_ptr), temp_r0);
            DS_FIELD_W(ds_ptr, var_r6, 0x1D0, 0);
        }
        var_r5 += 1;
        var_r6 += 0x28;
    } while (var_r5 < 0xCU);
    func_020100a4(arg0_va);
    func_0205e84c(arg0_va);
    return arg0_va;
}
