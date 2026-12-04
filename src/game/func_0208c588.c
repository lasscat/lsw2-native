/* Converted from lsw2-cpp (func_0208c588) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208c588 (100 bytes).
 * Names and types are inferred from the binary.
 */

void func_0208c588(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_r4;
    ds_ptr temp_r1 = (ds_ptr)((u32) arg0 + (u32) arg1 * 4u);

    if (DS_FIELD_R(u8, temp_r1, 0xC) == 0) {
        return;
    }
    DS_FIELD_W(u8, temp_r1, 0xC, 0U);
    temp_r4 = ((u32) DS_FIELD_R(u8, temp_r1, 0xF) >> 3) - 2;
    MI_DmaFill16Async(1u,
                      (ds_ptr)(func_02053b14((ds_ptr) arg2) + (temp_r4 << 6)),
                      0x40, (u32)((0x20 - temp_r4) << 6), 0, 0);
}
