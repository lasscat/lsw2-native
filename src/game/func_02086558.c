/* Converted from lsw2-cpp (func_02086558) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02086558(ds_ptr base, s32 bit) {
    u32 mask;
    u32 *table;
    s32 index;

    mask  = 1U << (bit & 0x1F);
    index = bit >> 5;
    table = (u32 *) (base + 0x44DC);
    table[index] &= ~mask;
    table[index] |= mask;
}
