/* Converted from lsw2-cpp (func_02086558) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_set_character_purchasable(ds_ptr base, s32 bit) {
    u32 mask;
    ds_ptr entry;
    s32 index;

    mask  = 1U << (bit & 0x1F);
    index = bit >> 5;
    entry = (u32)(base + 0x44DC + ((u32)index << 2));
    *DS_PTR(u32, entry) &= ~mask;
    *DS_PTR(u32, entry) |= mask;
}
