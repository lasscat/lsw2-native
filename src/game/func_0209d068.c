/* Converted from lsw2-cpp (func_0209d068) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209d068 (36 bytes).
 * Names and types are inferred from the binary.
 */
void func_0209d068(s32 arg0, ds_ptr arg1_va) {
    u8 *arg1 = (arg1_va != 0u) ? DS_PTR(u8, arg1_va) : NULL;
    u8 i = arg1[0x5DA];
    if (i >= 4) {
        return;
    }
    *DS_PTR(u16, (u32)arg0 + 0xF2u + (u32)i * 2u) += 1;
}
