/* Converted from lsw2-cpp (func_02096278) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02096278 (112 bytes).
 * Names and types are inferred from the binary.
 */
/* WIP reconstruction from USA ARM9 at 0x02096278 (112 bytes).
 * Inferred types and declarations need review; not integrated into the ROM.
 * compiler: 2.0/sp1p5; extra flags: (none)
 * See batch.json and tools/check_wip.py for byte-comparison results.
 */
void func_02096278(ds_ptr arg0) {
    s32 temp_r3;

    DS_FIELD_W(ds_ptr, arg0, 0, DS_ADDR(data_020ff874));
    DS_FIELD_W(s32, arg0, 4, 0);
    DS_FIELD_W(s32, arg0, 8, 0);
    DS_FIELD_W(s32, arg0, 0xC, 0);
    DS_FIELD_W(s32, arg0, 0x10, 0x1000);
    DS_FIELD_W(s32, arg0, 0x14, 0x1000);
    DS_FIELD_W(s32, arg0, 0x18, 0x1000);
    DS_FIELD_W(s8, arg0, 0x1C, 0);
    DS_FIELD_W(s8, arg0, 0x1D, 0);
    DS_FIELD_W(s8, arg0, 0x1E, 0);
    DS_FIELD_W(s8, arg0, 0x1F, 0);
    DS_FIELD_W(u8, arg0, 0x20, 0xFF);
    DS_FIELD_W(s8, arg0, 0x21, 0);
    DS_FIELD_W(s32, arg0, 0x28, 0);
    temp_r3                        = DS_GLOBAL(s32, data_02109c70);
    DS_GLOBAL(s32, data_02109c70)                  = temp_r3 + 1;
    DS_FIELD_W(s32, arg0, 0x24, temp_r3);
    DS_FIELD_W(s8, arg0, 0x21, 0);
    DS_FIELD_W(u8, arg0, 0x20, 0xFF);
}
