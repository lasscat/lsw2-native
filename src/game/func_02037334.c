/* Converted from lsw2-cpp (func_02037334) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02037334 (72 bytes).
 * Names and types are inferred from the binary.
 */
void func_02037334(ds_ptr arg0) {
    ds_ptr temp_r1;
    ds_ptr temp_r3;

    if (DS_FIELD_R(u8, arg0, 0x20) != 0) {
        temp_r1 = DS_FIELD_R(ds_ptr, arg0, 4);
        temp_r3 = temp_r1 + 0x60;
        if (temp_r3 != DS_ADDR(data_020ff9b4)) {
            DS_FIELD_W(s32, temp_r3, 0, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 0));
            DS_FIELD_W(s32, temp_r3, 4, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 4));
            DS_FIELD_W(s32, temp_r3, 8, (s32) DS_FIELD_R(s32, DS_ADDR(data_020ff9b4), 8));
        }
    }
    DS_FIELD_W(s8, arg0, 0xD, 0);
}
