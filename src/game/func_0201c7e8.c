/* Converted from lsw2-cpp (func_0201c7e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201c7e8 (44 bytes).
 * Names and types are inferred from the binary.
 */
void func_0201c7e8(ds_ptr arg0_va, ds_ptr arg1_va) {
    u16 *arg0 = (arg0_va != 0u) ? DS_PTR(u16, arg0_va) : NULL;
    u16 *arg1 = (arg1_va != 0u) ? DS_PTR(u16, arg1_va) : NULL;
    u32 i;

    i = 0;
    do {
        arg0[i + 1] = arg1[i + 1];
        i += 1;
    } while (i < 4);
    arg0[0] = arg1[0];
}
