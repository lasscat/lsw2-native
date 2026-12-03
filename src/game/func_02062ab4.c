/* Converted from lsw2-cpp (func_02062ab4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02062ab4 (48 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_02062ab4(s32 arg0, s32 arg1) {
    s32 t = func_02062d7c() & 0x7FFF;
    return arg0 + ((t * ((arg1 - arg0) + 1)) >> 0xF);
}
