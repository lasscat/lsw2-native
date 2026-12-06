/* Converted from lsw2-cpp (func_02062ae4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02062ae4 (44 bytes).
 * ARM passes arg0 in r0 to func_02062d10 and consumes its u32 result in r0.
 */

u32 func_02062ae4(s32 arg0) {
    u32 t = func_02062d10() & 0x7FFFu;
    return (t * (u32) (arg0 + 1) * 2u) >> 0x10;
}
