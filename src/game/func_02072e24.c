/* Converted from lsw2-cpp (func_02072e24) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02072e24 (48 bytes).
 * Names and types are inferred from the binary.
 */
void func_02072e24(void) {
    s32 var_r2;
    for (var_r2 = 0; var_r2 < 4; var_r2++) {
        /* ARM: str r1, [r0, r2, lsl #2] - word (x4) byte stride. */
        DS_FIELD_W(s32, DS_ADDR(data_02104d34), (u32) var_r2 * 4, 0);
    }
    /* ARM: str r1, [r0, #4] */
    DS_FIELD_W(s32, DS_ADDR(data_02104d20), 4, 0);
}
