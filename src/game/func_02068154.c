/* Converted from lsw2-cpp (func_02068154) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02068154 (56 bytes).
 * Names and types are inferred from the binary.
 */
/* WIP reconstruction from USA ARM9 at 0x02068154 (56 bytes).
 * Inferred types and declarations need review; not integrated into the ROM.
 * compiler: 2.0/sp1p5; extra flags: (none)
 * See batch.json and tools/check_wip.py for byte-comparison results.
 */
void func_02068154(ds_ptr arg0) {
    s32 temp_r3;

    temp_r3 = DS_FIELD_R(u8, arg0, 0) * 0x1A;
    DS_FIELD_W(s32, arg0, 4, func_02062ab4(
        DS_FIELD_R(u16, DS_ADDR(data_020ee044), (u32)temp_r3),
        DS_FIELD_R(u16, DS_ADDR(data_020ee046), (u32)temp_r3)));
}
