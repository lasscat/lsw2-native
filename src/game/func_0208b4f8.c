/* Converted from lsw2-cpp (func_0208b4f8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0208b4f8 (84 bytes).
 * Names and types are inferred from the binary.
 */

void func_0208b4f8(ds_ptr arg0) {
    s32 temp_r0;
    u32 var_r3;
    ds_ptr temp_r1;
    ds_ptr temp_r2;
    ds_ptr temp_r2_2;

    temp_r2                        = DS_FIELD_R(ds_ptr, arg0, 0x64);
    DS_FIELD_W(s32, temp_r2, 8, (s32) (DS_FIELD_R(s32, temp_r2, 8) & ~1));
    temp_r2_2                      = DS_FIELD_R(ds_ptr, arg0, 0x68);
    DS_FIELD_W(s32, temp_r2_2, 8, (s32) (DS_FIELD_R(s32, temp_r2_2, 8) & ~1));
    temp_r0                        = func_02053b14(arg0 + 8);
    var_r3                         = 0;
    do {
        temp_r1                          = (u32) temp_r0 + (u32) (var_r3 * 2);
        DS_FIELD_W(s16, temp_r1, 0x40A, 0x40);
        var_r3 += 1;
        DS_FIELD_W(s16, temp_r1, 0x44A, 0x40);
    } while (var_r3 < 6U);
}
