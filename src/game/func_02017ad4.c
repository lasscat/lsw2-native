/* Converted from lsw2-cpp (func_02017ad4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_02017ad4(ds_ptr arg0) {
    ds_ptr var_r1;
    ds_ptr temp_r0;
    ds_ptr var_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fd020));
    func_02055210(DS_ADDR(data_021094ac), arg0);
    var_r1 = DS_FIELD_R(ds_ptr, arg0, 0x54);
    if (var_r1 != 0) {
        var_r2  = DS_FIELD_R(ds_ptr, var_r1, 0x0);
        temp_r0 = (u32)arg0 + 0x54;
        if (var_r2 != temp_r0) {
            do {
                var_r1 = (u32)var_r2 + 4;
                var_r2 = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        DS_FIELD_W(ds_ptr, var_r1, 0x0, DS_FIELD_R(ds_ptr, arg0, 0x58));
    }
    func_0205c9ac((u32)arg0 + 0x2C);
    func_02008248((u32)arg0 + 0x10);
    func_02001900(arg0);
    func_0205e84c(arg0);
    return arg0;
}
