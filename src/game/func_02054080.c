/* Converted from lsw2-cpp (func_02054080) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02054080 (52 bytes).
 * Names and types are inferred from the binary.
 */
void func_02054080(ds_ptr arg0, s32 arg1, s32 arg2) {
    s32 temp_r1;

    DS_FIELD_W(u16, arg0, 0xE, (u16) (arg1 | (arg2 << 8)));
    if (DS_FIELD_R(u16, arg0, 0xE) == 0x10) {
        temp_r1 = DS_FIELD_R(u16, arg0, 0xA) & ~0xC0;
    } else {
        temp_r1 = (DS_FIELD_R(u16, arg0, 0xA) & ~0xC0) | 0x40;
    }
    DS_FIELD_W(u16, arg0, 0xA, temp_r1);
    DS_FIELD_W(u8, arg0, 0x1C, DS_FIELD_R(u8, arg0, 0x1C) | 4);
}
