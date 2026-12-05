/* Converted from lsw2-cpp (func_02065798) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02065798 (168 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_02065798(s32 arg0, ds_ptr arg1, ds_ptr arg2) {
    s32 var_r5;
    ds_ptr var_r6;
    ds_ptr var_r7;
    u8 var_r0;
    ds_ptr temp_r8;

    var_r7 = arg1;
    var_r0 = DS_FIELD_R(u8, var_r7, 0);
    var_r6 = arg2;
    var_r5 = 0;
    if (var_r0 != 0) {
        do {
            if (var_r0 == 0x40) {
                ds_strcpy(var_r6, DS_ADDR(data_021046fc) + ((u32)(DS_FIELD_R(u8, var_r7, 1) - 0x31) << 6));
                temp_r8 = DS_ADDR(data_021046fc) + ((u32)(DS_FIELD_R(u8, var_r7, 1) - 0x31) << 6);
                var_r5 += func_020e0db0(temp_r8);
                var_r6 = var_r6 + (u32)func_020e0db0(temp_r8);
                var_r7 += 2;
            } else {
                DS_FIELD_W(u8, var_r6, 0, var_r0);
                var_r5 += 1;
                if ((u32) DS_FIELD_R(u8, var_r7, 0) >= 0xF0U) {
                    var_r7 += 1;
                    var_r6 += 1;
                    DS_FIELD_W(u8, var_r6, 0, DS_FIELD_R(u8, var_r7, 0));
                }
                var_r7 += 1;
                var_r6 += 1;
            }
            var_r0 = DS_FIELD_R(u8, var_r7, 0);
        } while (var_r0 != 0);
    }
    DS_FIELD_W(u8, var_r6, 0, 0);
    return var_r5;
}
