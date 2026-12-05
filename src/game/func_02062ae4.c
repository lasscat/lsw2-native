/* Converted from lsw2-cpp (func_02062ae4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"

/* Reconstructed from USA ARM9 at 0x02062ae4 (44 bytes).
 * ARM passes arg0 in r0 to func_02062d10 and consumes its u32 result in r0.
 * The shared game_protos.h declares it as void(void); a local declaration
 * keeps the direct call target and the ARM-derived ABI without editing any
 * shared header or prototype.
 */
extern u32 func_02062d10(s32);

u32 func_02062ae4(s32 arg0) {
    u32 t = func_02062d10(arg0) & 0x7FFFu;
    return (t * (u32) (arg0 + 1) * 2u) >> 0x10;
}
