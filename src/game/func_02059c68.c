/* Converted from lsw2-cpp (func_02059c68) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02059c68 (72 bytes).
 * Names and types are inferred from the binary.
 */

void func_02059c68(s32 arg0, ds_ptr arg1) {
    s32 temp_r1;
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 0), DS_FIELD_R(u8, arg1, 1));
    if (temp_r0 == NULL) {
        return;
    }
    if (!(DS_FIELD_R(u16, temp_r0, 0xC) & 3)) {
        return;
    }
    if (DS_FIELD_R(u8, arg1, 2) != 0) {
        DS_FIELD_W(s32, temp_r0, 8, DS_FIELD_R(s32, temp_r0, 8) | 0x10000000);
        return;
    }
    DS_FIELD_W(s32, temp_r0, 8, DS_FIELD_R(s32, temp_r0, 8) & ~0x10000000);
}
