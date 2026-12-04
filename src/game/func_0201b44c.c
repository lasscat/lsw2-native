/* Converted from lsw2-cpp (func_0201b44c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0201b44c (64 bytes).
 * Names and types are inferred from the binary.
 */

s32 func_0201b44c(ds_ptr arg0) {
    ds_ptr temp_r0;
    ds_ptr temp_r4;
    s32 first;
    s32 second;

    temp_r0 = func_0205ab44(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 0x20), 2));
    temp_r4 = temp_r0 + 0xC + DS_FIELD_R(u16,
                  (temp_r0 + ((u32)DS_FIELD_R(u8, arg0, 0x1B) << 1)), 0xC);
    first   = func_0205ab44(DS_FIELD_R(u16, DS_FIELD_R(ds_ptr, arg0, 0x20), 0));
    second  = DS_FIELD_R(u16, temp_r4, 4);
    return first + second;
}
