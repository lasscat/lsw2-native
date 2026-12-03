/* Converted from lsw2-cpp (func_02087088) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02087088 (72 bytes).
 * Names and types are inferred from the binary.
 */
void func_02087088(void) {
    u32 var_r3;
    void *temp_r1;
    void **p;

    p                                     = (void **) DS_ADDR(data_0210930c);
    var_r3                                = 0;
    DS_FIELD_W(s32, DS_ADDR(data_02104d84), 0xC, (s32) ((DS_FIELD_R(s32, DS_ADDR(data_02104d84), 0xC) & ~1) | 1));
    do {
        temp_r1 = p[0x13 + var_r3];
        var_r3 += 1;
        if (temp_r1 != NULL) {
            DS_FIELD_W(s8, temp_r1, 0x5D6, 1);
        }
    } while (var_r3 < 4U);
}
