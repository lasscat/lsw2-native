/* Converted from lsw2-cpp (func_02086458) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02086458(ds_ptr base, s32 bit) {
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

    for (i = 0; i < 5; i++) {
        v = *(u16 *) ((u8 *) DS_ADDR(data_020eedac) + bit * 20 + i * 2 + 8);
        if (v != 0xfa) {
            func_020865ac(base, v);
        }
        b = *(u8 *) ((u8 *) DS_ADDR(data_020eebb8) + bit * 5 + i);
        if (b != 0xfa) {
            func_020865ac(base, b);
        }
    }

    b = *(u8 *) ((u8 *) DS_ADDR(data_020ef581) + bit * 24);
    if (b != 0x28) {
        func_02086600(base, b);
    }
}
