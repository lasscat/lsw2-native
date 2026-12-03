/* Converted from lsw2-cpp (func_0208c77c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208c77c.
 * Tests one bit of a 32-bit word table; index 0..15, bit = idx*11+10.
 */
s32 func_0208c77c(ds_ptr arg0_va, u32 arg1) {
    s32 *arg0 = (arg0_va != 0u) ? DS_PTR(s32, arg0_va) : NULL;
    s32 t;
    if (arg1 >= 0x10) {
        return 0;
    }
    t = arg1 * 0xb + 0xa;
    return (arg0[t >> 5] & (1 << (t & 0x1f))) ? 1 : 0;
}
