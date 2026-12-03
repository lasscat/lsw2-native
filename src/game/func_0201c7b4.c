/* Converted from lsw2-cpp (func_0201c7b4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201c7b4 (52 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0201c7b4(ds_ptr arg0_va, ds_ptr arg1_va) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    u16 *arg1 = (arg1_va != 0u) ? DS_PTR(u16, arg1_va) : NULL;
    u32 i;

    for (i = 0; i < 4; i++) {
        if (arg0[i + 1] != arg1[i + 1]) {
            return 0;
        }
    }
    return 1;
}
