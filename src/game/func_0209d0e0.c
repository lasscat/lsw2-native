/* Converted from lsw2-cpp (func_0209d0e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209d0e0 (28 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209d0e0(s32 arg0, s32 arg1) {
    ds_ptr addr = (u32)arg0 + 0x10Au + ((u32)arg1 << 1);
    (*DS_PTR(u16, addr)) += 1;
}
