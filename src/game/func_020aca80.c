/* Converted from lsw2-cpp (func_020aca80) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aca80 (80 bytes).
 * Names and types are inferred from the binary.
 */
void func_020aca80(s32 arg0) {
    s32 temp_lr;
    u8 var_r4;

    var_r4 = 0;
    do {
        temp_lr               = var_r4 * 0xA;
        DS_FIELD_W(s32, DS_ADDR(data_0210a0ec), (u32)var_r4 << 2, temp_lr | ((temp_lr + 2) << 8) | ((temp_lr + 4) << 0x10) | ((temp_lr + 8) << 0x18));
        var_r4 += 1;
    } while (var_r4 < 8U);
    func_020acad0(arg0, 0);
}
