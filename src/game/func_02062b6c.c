/* Converted from lsw2-cpp (func_02062b6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02062b6c (72 bytes).
 * Names and types are inferred from the binary.
 */
void game_rng_init_table(s32 arg0) {
    ds_ptr ip;
    s32 var_r3;
    s32 var_r2;

    ip                                  = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0x10);
    DS_FIELD_W(s32, DS_ADDR(data_02104344), 8, 0);
    var_r2                              = 0x270;
    var_r3                              = arg0 | 1;
    DS_FIELD_W(s32, ip, 0, var_r3);
    ip                                  += 4u;
    var_r2 -= 1;
    do {
        var_r3 = var_r3 * 0x10DCD;
        DS_FIELD_W(s32, ip, 0, var_r3);
        ip                              += 4u;
        var_r2 -= 1;
    } while (var_r2 > 0);
}
