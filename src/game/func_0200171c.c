/* Converted from lsw2-cpp (func_0200171c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0200171c (92 bytes).
 * Names and types are inferred from the binary.
 */
void func_0200171c(s32 arg0) {
    if (arg0 != 0) {
        DS_GLOBAL(s32, data_027e02a8) |= 0x200;
        return;
    }
    DS_GLOBAL(s32, data_027e02a8) &= ~0x200;
    DS_MMIO_W16(0x04000304u, DS_MMIO_R16(0x04000304u) | (0x8000));
    DS_FIELD_W(u8, DS_ADDR(data_02103374), 0x722, 0x80);
    DS_FIELD_W(u8, DS_ADDR(data_02103374), 0xE46, 0x80);
}
