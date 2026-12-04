/* Converted from lsw2-cpp (func_0209d134) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209d134 (28 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209d134(s32 arg0, s32 arg1) {
    u32 addr = (u32)arg0 + 0x11Au + (u32)arg1 * 2u;
    (*DS_PTR(u16, addr)) += 1;
}
