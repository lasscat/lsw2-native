/* Converted from lsw2-cpp (func_02006af8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02006af8 (44 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_02006af8(ds_ptr arg0_va, s32 arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (arg1 == arg0[i + 0x1B4]) {
            return 1;
        }
    }
    return 0;
}
