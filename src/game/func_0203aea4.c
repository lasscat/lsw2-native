/* Converted from lsw2-cpp (func_0203aea4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0203aea4 (60 bytes).
 * Names and types are inferred from the binary.
 */
void func_0203aea4(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r2;

    DS_FIELD_W(s8, arg0, 0xD, 0);
    temp_r0                    = DS_FIELD_R(ds_ptr, arg0, 4);
    temp_r2                    = temp_r0 + 0x60;
    if (temp_r2 == DS_ADDR(data_020ff9b4)) {
        return;
    }
    DS_FIELD_W(s32, temp_r2, 0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
    DS_FIELD_W(s32, temp_r2, 4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
    DS_FIELD_W(s32, temp_r2, 8, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
}
