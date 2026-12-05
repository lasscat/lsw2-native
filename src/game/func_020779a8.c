/* Converted from lsw2-cpp (func_020779a8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020779a8(ds_ptr arg0_va) {
    u32 fD0 = DS_FIELD_R(u8, arg0_va, 0xd0);
    /* ldr r6,[data_020fed4c + fD0 lsl #2]: word-sized pointer table read. */
    ds_ptr tbl = DS_PTR(u32, DS_ADDR(data_020fed4c))[fD0];
    ds_ptr pos = DS_ADDR(data_020ee580);
    u32 i;

    for (i = 0; i < 7; i++) {
        ds_ptr obj = DS_FIELD_R(u32, (ds_ptr)((u32)arg0_va + 0xf4u + (i << 2)), 0);
        s8 id = DS_FIELD_R(s8, (ds_ptr)((u32)arg0_va + 0x13eu + i), 0);

        func_0201c1e4(obj, DS_FIELD_R(s16, pos, 0xa2), DS_FIELD_R(s16, pos, 0xa4));

        if (func_0208671c(DS_ADDR(data_02104d90), id) != 0) {
            /* f14.nib (bits 12..15) = unsigned byte at pos+0x53. */
            u32 f14 = DS_FIELD_R(u32, obj, 0x14);
            DS_FIELD_W(u32, obj, 0x14,
                       (f14 & ~0xf000u) | ((u32)DS_FIELD_R(u8, pos, 0x53) << 12));
            clearDataAndInstructionCache(obj, (ds_ptr)((u32)tbl + (u32)id * 6u));
        } else {
            clearDataAndInstructionCache(obj, (ds_ptr)((u32)DS_ADDR(data_020ee464) + (u32)id * 6u));
        }

        DS_FIELD_W(u32, obj, 0x8, DS_FIELD_R(u32, obj, 0x8) & ~8u);
        pos = (ds_ptr)((u32)pos + 12u);
    }
}
