/* Converted from lsw2-cpp (func_02062fe0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02062fe0 (116 bytes).
 * Names and types are inferred from the binary.
 */
/* WIP reconstruction from USA ARM9 at 0x02062fe0 (116 bytes).
 * Inferred types and declarations need review; not integrated into the ROM.
 * compiler: 2.0/sp1p5; extra flags: (none)
 * See batch.json and tools/check_wip.py for byte-comparison results.
 */
s32 func_02062fe0(s32 arg0) {
    s32 temp_r4;

    func_020631fc();
    temp_r4 = arg0 * 0xC;
    func_02085d94(DS_ADDR(data_02104d90), (s32 *) (DS_ADDR(data_02104388) + temp_r4));
    *((s32 *) (DS_ADDR(data_02104388) + temp_r4)) = 0xFDDB597D;
    func_020632b4((s32 *) (DS_ADDR(data_02104388) + temp_r4), 0xC);
    func_0206325c(arg0);
    *((u8 *) (DS_ADDR(data_021043ac) + arg0)) = 0;
    if (func_02063444(arg0) != 0) {
        return 0;
    }
    return 2;
}
