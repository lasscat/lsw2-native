/* Converted from lsw2-cpp (func_020b8cd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b8cd0 (92 bytes).
 * Names and types are inferred from the binary.
 */
void func_020b8cd0(s32 arg0) {
    ds_ptr temp_r4;
    u8 *temp_r1;

    if (arg0 == 0xFF) {
        return;
    }
    temp_r4 = DS_GLOBAL(s32, data_0210daf0) + 0x3C + (u32)arg0 * 0x24;
    func_0205e624(temp_r4, 0, 0x24);
    DS_FIELD_W(u8, temp_r4, 0x8, 0xFF);
    temp_r1                       = DS_PTR(u8, temp_r4 + 0x21);
    temp_r1[0] &= ~3;
    temp_r1[0] &= ~0xC;
    temp_r1[0] &= ~0x30;
}
