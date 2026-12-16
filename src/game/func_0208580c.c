/* Converted from lsw2-cpp (func_0208580c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208580c (316 bytes).
 * Names and types are inferred from the binary.
 */

void game_save_init_state(s32 arg0) {
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    u8 var_ip;
    u8 var_lr;
    u8 var_r10;

    for (var_ip = 0; var_ip < 2; var_ip++) {
        for (var_lr = 0; var_lr < 3; var_lr++) {
            for (var_r10 = 0; var_r10 < 5; var_r10++) {
                DS_FIELD_W(s16, (arg0 + (var_ip * 0x24) + (var_lr * 0xC) + (var_r10 * 2)), 0x443E, 0xFA);
            }
            DS_FIELD_W(s8, (arg0 + (var_ip * 0x24) + (var_lr * 0xC)), 0x4448, 0x28);
        }
    }
    var_r0 = func_0205e80c(0xB4, 3, 4);
    if (var_r0 != 0) {
        var_r0 = func_0209b61c(var_r0);
    }
    DS_FIELD_W(s32, arg0, 0x2AD0, var_r0);
    var_r0_2                       = func_0205e80c(0x14, 3, 4);
    if (var_r0_2 != 0) {
        var_r0_2 = func_0206ac84(var_r0_2);
    }
    DS_FIELD_W(s32, arg0, 0x2AD4, var_r0_2);
    var_r0_3                       = func_0205e80c(0x14, 3, 4);
    if (var_r0_3 != 0) {
        var_r0_3 = func_020b0c74(var_r0_3);
    }
    DS_FIELD_W(s32, arg0, 0x2BB8, var_r0_3);
    var_r0_4                       = func_0205e80c(0x40, 3, 4);
    if (var_r0_4 != 0) {
        var_r0_4 = func_0207f488(var_r0_4);
    }
    DS_FIELD_W(s32, arg0, 0x2AD8, var_r0_4);
    DS_FIELD_W(s8, arg0, 0x2BB4, 0);
    func_0208642c(arg0);
    game_save_reset_state(arg0);
    game_rtc_read_datetime_masked(arg0 + 0x44AC, 3);
    func_0208d218(arg0 + 0x2BC0);
}
