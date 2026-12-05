/* Converted from lsw2-cpp (func_02093154) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02093154 (92 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_02093154(s32 arg0, s32 arg1) {
    ds_ptr temp_r3;
    ds_ptr var_ip;
    ds_ptr result = 0;

    var_ip = DS_FIELD_R(ds_ptr, (DS_ADDR(data_021019f4) + ((u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u)), 4);
    while (var_ip != 0) {
        temp_r3 = DS_FIELD_R(ds_ptr, var_ip, 0);
        if ((DS_FIELD_R(u16, temp_r3, 0xC) == 4) && (arg1 == DS_FIELD_R(u16, temp_r3, 0x212))) {
            result = temp_r3;
            break;
        }
        var_ip = DS_FIELD_R(ds_ptr, var_ip, 4);
    }
    return result;
}
