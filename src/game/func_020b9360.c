/* Converted from lsw2-cpp (func_020b9360) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b9360 (44 bytes).
 * Names and types are inferred from the binary.
 */
void func_020b9360(s32 arg0) {
    u16 i = *(u16 *) (DS_ADDR(data_02100a76) + (arg0 * 4));
    func_020ba86c(*(u16 *) (DS_ADDR(data_02100d98) + (i * 4)));
}
