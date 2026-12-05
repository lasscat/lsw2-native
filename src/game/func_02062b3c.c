/* Converted from lsw2-cpp (func_02062b3c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"

/* Reconstructed from USA ARM9 at 0x02062b3c (48 bytes).
 * Names and types are inferred from the binary.
 */

/* The frozen ARM calls func_02062d10 with r0 still holding arg0 and consumes
 * its r0 result.  game_protos.h carries only a void(void) placeholder, so
 * declare the ABI-correct function locally; no shared prototype is edited and
 * no indirect function-pointer call is introduced.
 */
typedef u32 fn_02062d10_t(void);
extern fn_02062d10_t func_02062d10;

s32 func_02062b3c(u32 arg0) {
    u32 t;

    t = func_02062d10() & 0x7FFFu;
    if (arg0 >= (t * 101u) >> 15) {
        return 1;
    }
    return 0;
}
