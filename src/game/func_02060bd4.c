/* Converted from lsw2-cpp (func_02060bd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02060bd4 (68 bytes).
 * Names and types are inferred from the binary.
 */
void func_02060bd4(s32 arg0) {
    s32 temp_r1;
    u32 var_r3;
    void *var_r1;

    temp_r1                                     = arg0 * 0x724;
    var_r3                                      = 0;
    *((u8 *) (DS_ADDR(data_02103a94) + temp_r1)) = 0;
    var_r1                                      = (s32 *) (DS_ADDR(data_02103374) + temp_r1);
    do {
        var_r3 += 1;
        DS_FIELD_W(u8, var_r1, 0x700, 0);
        var_r1 += 1;
    } while (var_r3 < 0x20U);
}
