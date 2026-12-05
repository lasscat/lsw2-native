/* Converted from lsw2-cpp (func_02062a7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"

/* Reconstructed from USA ARM9 at 0x02062a7c (56 bytes).
 * Names and types are inferred from the binary.
 */

/* The frozen ARM passes r0 = arg0 to func_02062d10 and consumes its r0
 * result.  game_protos.h carries only a void(void) placeholder, so declare
 * the ABI-correct function locally instead of routing through ds_lookup_fn.
 */
typedef s32 fn_02062d10_t(s32);
extern fn_02062d10_t func_02062d10;

s32 func_02062a7c(s32 arg0, s32 arg1) {
    s32 temp_r0;

    if (arg0 == arg1) {
        return arg0;
    }
    temp_r0 = func_02062d10(arg0) & 0x7FFF;
    return arg0 + ((temp_r0 * ((arg1 - arg0) + 1)) >> 0xF);
}
