/* Converted from lsw2-cpp (func_02062d10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02062d10 (108 bytes).
 * Names and types are inferred from the binary.
 */
/* WIP reconstruction from USA ARM9 at 0x02062d10 (108 bytes).
 * Inferred types and declarations need review; not integrated into the ROM.
 * compiler: 2.0/sp1p5; extra flags: (none)
 * See batch.json and tools/check_wip.py for byte-comparison results.
 */
u32 func_02062d10(void) {
    s32 temp_r0;
    s32 temp_r3_3;
    s32 temp_r3_4;
    ds_ptr temp_r3;
    u32 temp_r0_2;
    u32 temp_r3_2;
    u32 res;

    temp_r0                             = DS_FIELD_R(s32, DS_ADDR(data_02104344), 8) - 1;
    DS_FIELD_W(s32, DS_ADDR(data_02104344), 8, temp_r0);
    if (temp_r0 < 0) {
        res = func_02062bb4();
        DS_FIELD_W(s8, DS_ADDR(data_02104344), 0, (s8) res);
        return res;
    }
    temp_r3                                = DS_FIELD_R(ds_ptr, DS_ADDR(data_02104344), 0xC);
    DS_FIELD_W(ds_ptr, DS_ADDR(data_02104344), 0xC, temp_r3 + 4);
    temp_r3_2                              = DS_FIELD_R(u32, temp_r3, 0);
    temp_r3_3                              = temp_r3_2 ^ (temp_r3_2 >> 0xB);
    temp_r3_4                              = temp_r3_3 ^ (0x9D2C5680 & (temp_r3_3 << 7));
    temp_r0_2                              = temp_r3_4 ^ (0xEFC60000 & (temp_r3_4 << 0xF));
    res                                    = temp_r0_2 ^ (temp_r0_2 >> 0x12);
    DS_FIELD_W(s8, DS_ADDR(data_02104344), 0, (s8) res);
    return res;
}
