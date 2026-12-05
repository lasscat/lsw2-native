/* Converted from lsw2-cpp (func_02095fc4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02095fc4 (84 bytes).
 * Appends a 3-byte record to a table and swaps a byte with a side buffer.
 */
void func_02095fc4(s32 a0, s32 a1, s32 a2, s32 a3) {
    ds_ptr base = (ds_ptr) a0;

    DS_FIELD_W(u8, base + (u32)DS_FIELD_R(s32, base, 0x304) * 3u, 4, (u8)a2);
    DS_FIELD_W(u8, base + (u32)DS_FIELD_R(s32, base, 0x304) * 3u, 5, (u8)a3);
    DS_FIELD_W(u8, base + (u32)DS_FIELD_R(s32, base, 0x304) * 3u, 6,
               DS_FIELD_R(u8, DS_FIELD_R(ds_ptr, base, 0), (u32)a1));
    DS_FIELD_W(u8, DS_FIELD_R(ds_ptr, base, 0), (u32)a1, (u8)DS_FIELD_R(s32, base, 0x304));
    DS_FIELD_W(s32, base, 0x304, DS_FIELD_R(s32, base, 0x304) + 1);
}
