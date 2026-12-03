/* Converted from lsw2-cpp (func_0207c450) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0207c450 (40 bytes).
 * Names and types are inferred from the binary.
 */
void func_0207c450(ds_ptr arg0_va) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 var_r3;

    var_r3  = 0;
    arg0[1] = 0;
    do {
        arg0[var_r3 + 2] = 0x64;
        var_r3 += 1;
    } while (var_r3 < 8);
    arg0[0] = 0x64;
}
