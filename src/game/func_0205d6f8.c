/* Converted from lsw2-cpp (func_0205d6f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205d6f8 (52 bytes).
 * Names and types are inferred from the binary.
 */
/* WIP reconstruction from USA ARM9 at 0x0205d6f8 (52 bytes).
 * Inferred types and declarations need review; not integrated into the ROM.
 * compiler: 2.0/sp1p5; extra flags: (none)
 * See batch.json and tools/check_wip.py for byte-comparison results.
 */
ds_ptr func_0205d6f8(ds_ptr arg0_va, s32 arg1) {
    func_0205d378(arg0_va, (s32)((u32)arg0_va + 0x14u));
    DS_FIELD_W(ds_ptr, arg0_va, 0, DS_ADDR(data_020fe5dc));
    func_0205df00((ds_ptr)((u32)arg0_va + 0x14u), arg1);
    return arg0_va;
}
