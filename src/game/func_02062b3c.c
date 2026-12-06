/* Converted from lsw2-cpp (func_02062b3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02062b3c (48 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_02062b3c(u32 arg0) {
    u32 t;

    t = func_02062d10() & 0x7FFFu;
    if (arg0 >= (t * 101u) >> 15) {
        return 1;
    }
    return 0;
}
