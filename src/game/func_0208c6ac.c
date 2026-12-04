/* Converted from lsw2-cpp (func_0208c6ac) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Tests one bit of a 32-bit bitmap: bit (a1 * 11 + a2) of the table at a0.
   a1 is an unsigned index and must be below 0x10. */
s32 func_0208c6ac(s32 a0, s32 a1, s32 a2) {
    s32 bit;
    ds_ptr entry;
    if ((u32) a1 >= 0x10) {
        return 0;
    }
    bit   = a1 * 11 + a2;
    entry = (u32)((u32)a0 + ((u32)(bit >> 5) << 2));
    return (*DS_PTR(s32, entry) & (1 << (bit & 0x1f))) ? 1 : 0;
}
