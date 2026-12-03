/* Converted from lsw2-cpp (func_02027348) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02027348 (64 bytes).
 * Names and types are inferred from the binary.
 */
void func_02027348(ds_ptr arg0, ds_ptr arg1) {
    volatile u16 sp0;
    u16 temp_r3;

    temp_r3                   = DS_FIELD_R(u16, arg1, 0);
    DS_FIELD_W(u16, arg0, 0, temp_r3);
    sp0                       = temp_r3;
    DS_FIELD_W(u8, arg0, 2, DS_FIELD_R(u8, arg1, 2));
    DS_FIELD_W(u8, arg0, 3, DS_FIELD_R(u8, arg1, 3));
    DS_FIELD_W(u8, arg0, 4, DS_FIELD_R(u8, arg1, 4));
    DS_FIELD_W(u8, arg0, 5, DS_FIELD_R(u8, arg1, 5));
}
