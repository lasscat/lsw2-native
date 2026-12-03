/* Converted from lsw2-cpp (func_0205942c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205942c (100 bytes).
 * Names and types are inferred from the binary.
 */

void func_0205942c(s32 arg0, ds_ptr arg1) {
    s32 temp_r1;
    void *temp_r0;

    temp_r0 = func_02067080(arg0, DS_FIELD_R(u8, arg1, 1), DS_FIELD_R(u8, arg1, 2));
    if (temp_r0 == NULL) {
        return;
    }
    if (DS_FIELD_R(u8, arg1, 0) != 0) {
        DS_FIELD_W(s32, temp_r0, 8, DS_FIELD_R(s32, temp_r0, 8) | 0x02000000);
        if (DS_FIELD_R(s32, temp_r0, 0x84) == 1) {
            DS_FIELD_W(s32, temp_r0, 0x84, 2);
        }
        return;
    }
    DS_FIELD_W(s32, temp_r0, 8, DS_FIELD_R(s32, temp_r0, 8) & ~0x02000000);
    if (DS_FIELD_R(s32, temp_r0, 0x84) == 2) {
        DS_FIELD_W(s32, temp_r0, 0x84, 1);
    }
}
