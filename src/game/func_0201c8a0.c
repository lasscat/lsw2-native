/* Converted from lsw2-cpp (func_0201c8a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201c8a0 (140 bytes).
 * Names and types are inferred from the binary.
 */
void func_0201c8a0(ds_ptr arg0_va, s32 arg1) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    u32 var_r6;
    s32 var_r7;

    if (func_0201c814() != 0) {
        return;
    }
    var_r7 = 0;
    if (DS_GLOBAL(s32, data_027e02a8) & (4 << DS_GLOBAL(s32, data_027e02a4))) {
        DS_GLOBAL(s32, data_027e02a8) |= 0x80;
        var_r7 = 1;
    }
    var_r6 = 0;
    do {
        func_0201c92c(arg0, arg1, var_r6, var_r7);
        var_r6 += 1;
    } while (var_r6 < 4U);
    DS_GLOBAL(s32, data_027e02a8) &= ~0x80;
    *arg0 |= 0x40;
}
