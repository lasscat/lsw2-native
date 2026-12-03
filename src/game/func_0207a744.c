/* Converted from lsw2-cpp (func_0207a744) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0207a744(s32 a0) {
    s32 i;
    for (i = 0; i < 0x14; i++) {
        s32 *p = ((s32 *) a0)[0x37 + i];
        p[2] &= ~1;
    }
}
