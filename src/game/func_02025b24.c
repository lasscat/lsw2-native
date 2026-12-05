/* Converted from lsw2-cpp (func_02025b24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02025b24 (140 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02025b24(ds_ptr arg0) {
    ds_ptr var_r0;
    ds_ptr var_r1;
    ds_ptr var_r1_2;
    ds_ptr temp_r0;
    ds_ptr var_r2;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020fda80));
    var_r1                         = DS_FIELD_R(ds_ptr, arg0, 0x224);
    var_r0                         = var_r1;
    if (var_r1 != 0) {
        var_r0 = (u32)var_r1 - 4;
    }
    if (var_r0 != 0) {
        if (var_r1 != 0) {
            var_r1 = (u32)var_r1 - 4;
        }
        DS_FIELD_W(s32, var_r1, 8, (s32) (DS_FIELD_R(s32, var_r1, 8) | 2));
    }
    var_r1_2 = DS_FIELD_R(ds_ptr, arg0, 0x224);
    if (var_r1_2 != 0) {
        var_r2  = DS_FIELD_R(ds_ptr, var_r1_2, 0);
        temp_r0 = (u32)arg0 + 0x224;
        if (var_r2 != temp_r0) {
            do {
                var_r1_2 = (u32)var_r2 + 4;
                var_r2   = DS_FIELD_R(ds_ptr, var_r2, 4);
            } while (var_r2 != temp_r0);
        }
        DS_FIELD_W(ds_ptr, var_r1_2, 0, DS_FIELD_R(ds_ptr, arg0, 0x228));
    }
    func_020120ac(arg0);
    func_0205e84c(arg0);
    return arg0;
}
