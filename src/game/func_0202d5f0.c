/* Converted from lsw2-cpp (func_0202d5f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0202d5f0 (48 bytes).
 * Names and types are inferred from the binary.
 */
void func_0202d5f0(ds_ptr arg0, s32 arg1, s8 arg2) {
    u8 byteval = DS_FIELD_R(u8, DS_ADDR(data_020ff7de), ((u32)DS_FIELD_R(u8, arg0, 1) << 3));
    s16 value = DS_FIELD_R(s16, DS_ADDR(data_020f6a74), ((u32)byteval << 4) + ((u32)arg2 << 1));

    DS_FIELD_W(s16, arg0, 4, value);
    DS_FIELD_W(s8, arg0, 2, arg2);
}
