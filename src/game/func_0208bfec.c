/* Converted from lsw2-cpp (func_0208bfec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208bfec (56 bytes).
 * Names and types are inferred from the binary.
 */
void func_0208bfec(ds_ptr arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u32 t = DS_FIELD_R(u32, arg0, (u32)(i + 0x15) * 4u);
        if (t != 0) {
            DS_FIELD_W(u32, t, 0x8, DS_FIELD_R(u32, t, 0x8) | 1u);
        }
    }
    DS_FIELD_W(u32, arg0, 0x78, DS_FIELD_R(u32, arg0, 0x78) & ~4u);
}
