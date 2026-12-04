/* Converted from lsw2-cpp (func_0209d020) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209d020 (24 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209d020(s32 arg0, s32 arg1) {
    ds_ptr va = (ds_ptr)((u32)arg0 + 0xDC + ((u32)arg1) * 2);
    *DS_PTR(u16, va) += 1;
}
