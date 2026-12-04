/* Converted from lsw2-cpp (func_0209d038) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209d038 (24 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209d038(s32 arg0, s32 arg1) {
    (*DS_PTR(u16, (u32)arg0 + 0xE4u + (u32)arg1 * 2u)) += 1;
}
