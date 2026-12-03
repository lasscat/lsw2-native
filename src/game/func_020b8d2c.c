/* Converted from lsw2-cpp (func_020b8d2c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b8d2c (84 bytes).
 * Names and types are inferred from the binary.
 */
void func_020b8d2c(s32 arg0) {
    ds_ptr temp_r4;

    if (arg0 == 0xFF) {
        return;
    }
    temp_r4 = DS_GLOBAL(s32, data_0210daf0) + 0x4BC + (arg0 << 5);
    func_0205e624(temp_r4, 0, 0x20);
    DS_FIELD_W(u8, temp_r4, 0xA, 0xFF);
    DS_FIELD_W(u8, temp_r4, 0x11, (u8) (DS_FIELD_R(u8, temp_r4, 0x11) & ~0xC));
    DS_FIELD_W(s16, temp_r4, 0x12, 0x400);
}
