/* Converted from lsw2-cpp (func_02086458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_save_unlock_character(ds_ptr base, s32 bit) {
    u32 mask;
    u32 *table;
    s32 index;
    u8 i;
    u16 v;
    u8 b;

    mask  = 1U << (bit & 0x1F);
    index = bit >> 5;
    table = DS_PTR(u32, base + 0x44CCu);
    table[index] &= ~mask;
    table[index] |= mask;

    if (func_02086588((s32) base, bit)) {
        table = DS_PTR(u32, base + 0x44DCu);
        table[index] &= ~mask;
    }

    u32 entry = (u32)bit;
    for (i = 0; i < 5; i++) {
        v = DS_FIELD_R(u16, DS_ADDR(data_020eedac), entry * 20u + i * 2u + 8u);
        if (v != 0xfa) {
            func_020865ac(base, v);
        }
        b = DS_FIELD_R(u8, DS_ADDR(data_020eebb8), entry * 5u + i);
        if (b != 0xfa) {
            func_020865ac(base, b);
        }
    }

    b = DS_FIELD_R(u8, DS_ADDR(data_020ef581), entry * 24u);
    if (b != 0x28) {
        func_02086600(base, b);
    }
}
