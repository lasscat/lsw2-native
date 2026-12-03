/* Converted from lsw2-cpp (func_02074c7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02074c7c(ds_ptr base, s32 index, s32 clear) {
    volatile u8 *p = base + 2;
    u32 value;
    if (clear) {
        value = p[index * 2] & ~0x40;
    } else {
        value = p[index * 2] | 0x40;
    }
    p[index * 2] = value;
}
