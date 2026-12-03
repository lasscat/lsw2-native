/* Converted from lsw2-cpp (func_02066b84) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02066b84 (56 bytes).
 * Converts an array of bytes into an array of u16 codes.
 */

void func_02066b84(ds_ptr arg0_va, u32 arg1, ds_ptr arg2_va) {
    u8 *arg0 = (arg0_va != 0u) ? DS_PTR(u8, arg0_va) : NULL;
    u16 *arg2 = (arg2_va != 0u) ? DS_PTR(u16, arg2_va) : NULL;
    u32 i;
    for (i = 0; i < arg1; i++) {
        arg2[i] = func_02066bbc(arg0[i]);
    }
}
