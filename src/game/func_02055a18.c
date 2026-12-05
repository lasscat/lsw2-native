/* Converted from lsw2-cpp (func_02055a18) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02055a18 (164 bytes).
 *
 * Fills one 0x18-byte vertex slot (index DS_GLOBAL(s32, data_027e02a4)) of the ITCM vertex
 * arrays that start at DS_ADDR(data_02101dcc).  The individual fields are reached as
 * byte offsets from that base, so every access carries its own address
 * constant.
 */
void func_02055a18(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    s32 idx = DS_GLOBAL(s32, data_027e02a4) * 0x18;

    *DS_PTR(u8,  DS_ADDR(data_02101dcc) +  0 + idx) = 1;
    *DS_PTR(u16, DS_ADDR(data_02101dcc) +  6 + idx) = a5;
    *DS_PTR(s16, DS_ADDR(data_02101dcc) +  4 + idx) = a5;
    *DS_PTR(u16, DS_ADDR(data_02101dcc) +  8 + idx) = a2;
    *DS_PTR(u16, DS_ADDR(data_02101dcc) + 10 + idx) = a4;
    *DS_PTR(u16, DS_ADDR(data_02101dcc) + 14 + idx) = a1;
    *DS_PTR(u16, DS_ADDR(data_02101dcc) + 12 + idx) = a3;
    *DS_PTR(u16, DS_ADDR(data_02101dcc) + 18 + idx) = *DS_PTR(u16, DS_ADDR(data_02101dcc) + 8 + idx);
    *DS_PTR(u16, DS_ADDR(data_02101dcc) +  2 + idx) = a0;
    *DS_PTR(u32, DS_ADDR(data_02101dcc) + 20 + idx) = (u32)DS_GLOBAL(s32, data_027e02a4);
}
