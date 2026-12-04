/* Converted from lsw2-cpp (func_0209d118) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209d118 (28 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209d118(s32 arg0, s32 arg1) {
    ds_ptr va = (ds_ptr)((u32)arg0 + 0x112u + ((u32)arg1 << 1));
    (*DS_PTR(u16, va)) += 1;
}
