/* Converted from lsw2-cpp (func_02063948) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02063948 (32 bytes).
 * Names and types are inferred from the binary.
 */
u8 func_02063948(s32 arg0, s32 arg1) {
    u8 *base = DS_PTR(u8, DS_ADDR(data_021043c4));
    return base[arg0 * 0x32 + arg1 * 0xA];
}
