/* Converted from lsw2-cpp (func_0208dd20) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208dd20 (32 bytes).
 * Names and types are inferred from the binary.
 */
ds_ptr func_0208dd20(u32 arg0) {
    return DS_ADDR(data_020f2014) + (u32) ((s32) func_0208dc48(arg0) - 0x164) * 3u;
}
