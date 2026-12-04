/* Converted from lsw2-cpp (func_0200c66c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200c66c (104 bytes).
 * Names and types are inferred from the binary.
 */
void func_0200c66c(ds_ptr arg0) {
    u32 var_r4;
    u8 temp_ip;
    s32 var_r5;
    ds_ptr var_r0;

    var_r0 = arg0;
    var_r4 = 0;
    var_r5 = 0x18;
    do {
        if (DS_FIELD_R(u8, var_r0, 0x3CD) == 1) {
            if ((s32) DS_FIELD_R(s8, var_r0, 0x3CF) < 0) {
                DS_FIELD_W(s8, var_r0, 0x3CC, 0);
                goto block_6;
            }
            temp_ip                        = var_r5;
            DS_FIELD_W(s8, var_r0, 0x3CE, var_r5);
            var_r5 += 1;
            DS_FIELD_W(u8, DS_ADDR(data_027e02bc), DS_FIELD_R(s8, var_r0, 0x3CF), temp_ip);
        }
        DS_FIELD_W(s8, var_r0, 0x3CC, 0);
    block_6:
        var_r4 += 1;
        var_r0 += 0x38;
    } while (var_r4 < 0xAU);
}
