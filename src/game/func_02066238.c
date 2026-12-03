/* Converted from lsw2-cpp (func_02066238) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02066238 (160 bytes).
 * Names and types are inferred from the binary.
 */
void func_02066238(ds_ptr arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    u8 temp_r2;
    u8 *var_ip_2;
    u8 temp_r3;
    u8 *var_ip;
    u8 temp_r3_2;
    u8 temp_r2_2;
    s32 var_lr;
    s32 var_lr_2;
    s32 var_r5;
    s32 var_r4;

    if (DS_FIELD_R(s32, arg0, 0x2C) == 1) {
        var_lr = 8;
        do {
            var_r4 = 4;
            var_ip = arg1 + 7;
            do {
                temp_r2 = *arg1;
                var_r4 -= 1;
                *arg1 = *var_ip;
                arg1 += 1;
                *var_ip = temp_r2;
                var_ip -= 1;
            } while (var_r4 > 0);
            var_lr -= 1;
            arg1 += 4;
        } while (var_lr > 0);
        return;
    }
    var_lr_2 = 8;
    do {
        var_r5   = 2;
        var_ip_2 = arg1 + 3;
        do {
            temp_r2_2 = *var_ip_2;
            temp_r3_2 = *arg1;
            var_r5 -= 1;
            *arg1 = (temp_r2_2 * 0x10) | ((s32) temp_r2_2 >> 4);
            arg1 += 1;
            *var_ip_2 = (temp_r3_2 * 0x10) | ((s32) temp_r3_2 >> 4);
            var_ip_2 -= 1;
        } while (var_r5 > 0);
        var_lr_2 -= 1;
        arg1 += 2;
    } while (var_lr_2 > 0);
}
