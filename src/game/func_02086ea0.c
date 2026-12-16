/* Converted from lsw2-cpp (func_02086ea0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 f0;
    u8 f1;
    s16 f2;} Entry;

void game_save_complete_level(ds_ptr base, s32 bit) {
    u32 mask;
    ds_ptr table;
    s32 index;
    u16 i;

    mask  = 1U << (bit & 0x1F);
    index = bit >> 5;
    table = base + 0x4520;
    DS_PTR(u32, table)[index] &= ~mask;
    DS_PTR(u32, table)[index] |= mask;
    for (i = 0; i < 0xFA; i++) {
        if (DS_PTR(Entry, DS_ADDR(data_020f4910))[i].f0 == 4 && DS_PTR(Entry, DS_ADDR(data_020f4910))[i].f2 == bit) {
            func_020865ac(base, i);
        }
    }
}
