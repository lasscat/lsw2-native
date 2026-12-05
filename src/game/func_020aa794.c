/* Converted from lsw2-cpp (func_020aa794) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020aa794 (44 bytes).
 * Names and types are inferred from the binary.
 */
void func_020aa794(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr temp_r0 = DS_FIELD_R(ds_ptr, arg0, 0x1D0);
    ds_ptr temp_r2 = temp_r0 + 0xB0;
    if (arg1 == temp_r2) {
        return;
    }
    DS_FIELD_W(s32, arg1, 0, (s32) DS_FIELD_R(s32, temp_r2, 0));
    DS_FIELD_W(s32, arg1, 4, (s32) DS_FIELD_R(s32, temp_r2, 4));
    DS_FIELD_W(s32, arg1, 8, (s32) DS_FIELD_R(s32, temp_r2, 8));
}
