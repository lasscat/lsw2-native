/* Converted from lsw2-cpp (func_0207788c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207788c(ds_ptr arg0_va) {
    ds_ptr table;
    ds_ptr e_va = DS_ADDR(data_020ee580);
    u32 i;
    s32 n = 3;

    /* ldr r6,[data_020fed4c + tableIdx*4] is a word, not a byte pointer. */
    table = DS_FIELD_R(ds_ptr, DS_ADDR(data_020fed4c),
                       (u32) DS_FIELD_R(u8, arg0_va, 0xD0) << 2);

    for (i = 0; i < 7; i++) {
        ds_ptr spr = DS_FIELD_R(ds_ptr, arg0_va, 0xF4 + ((u32) i << 2));
        s8 id      = DS_FIELD_R(s8, arg0_va, 0x130 + (u32) i);
        u8 pal     = DS_FIELD_R(u8, e_va, 0x53);
        u32 p;

        func_0201c1e4(spr,
                      (s32) DS_FIELD_R(s16, e_va, 0xA2),
                      (s32) DS_FIELD_R(s16, e_va, 0xA4));

        if (func_0208671c((s32) DS_ADDR(data_02104d90), (s32) id + 0x16) != 0) {
            p = DS_FIELD_R(u32, spr, 0x14);
            DS_FIELD_W(u32, spr, 0x14,
                       (p & ~0xF000u) | (((u32) pal << 28) >> 16));
            clearDataAndInstructionCache(spr, DS_ADDR(data_020ee2c8) + 6);
            DS_FIELD_W(u32, spr, 0x08, DS_FIELD_R(u32, spr, 0x08) | 0x8u);
            DS_FIELD_W(u8, spr, 0x18, (u8) n);
            DS_FIELD_W(u8, spr, 0x19, (u8) n);
        } else {
            p = DS_FIELD_R(u32, spr, 0x14);
            DS_FIELD_W(u32, spr, 0x14,
                       (p & ~0xF000u) | (((u32) pal << 28) >> 16));
            clearDataAndInstructionCache(spr, table + (u32) ((s32) id * 6));
            DS_FIELD_W(u32, spr, 0x08, DS_FIELD_R(u32, spr, 0x08) & ~0x8u);
        }
        e_va += 12;
    }
}
