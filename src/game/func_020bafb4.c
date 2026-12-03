/* Converted from lsw2-cpp (func_020bafb4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020bafb4 (116 bytes).
 * Names and types are inferred from the binary.
 */

/* Sets the timer of a sound channel from a hardware division (DIVCNT 32/64 mode). */
void func_020bafb4(ds_ptr arg0) {
    s32 denom;

    if (DS_FIELD_R(u8, arg0, 1) != 3) {
        return;
    }
    SND_WaitForFreeCommand(1);
    denom                                                = DS_FIELD_R(s32, arg0, 8);
    DS_MMIO_W16(0x04000280, 0U);
    DS_MMIO_W32(0x04000280u + 0x10, 0xFFB0FF);
    DS_MMIO_W64(0x04000298u, (u64) (u32) denom);
    do {

    } while (DS_MMIO_R16(0x04000280) & 0x8000);
    SND_SetChannelTimer(1 << DS_FIELD_R(u8, arg0, 2), DS_MMIO_R32(0x040002A0u));
}
