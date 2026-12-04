/* Converted from lsw2-cpp (func_0209d08c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209d08c(s32 a0, u32 a1, s32 a2) {
    if (DS_FIELD_R(s8, a0, 0xf0) == -1) {
        DS_FIELD_W(s8, a0, 0xf0, (s8) a2);
    }
    DS_FIELD_W(u32, a0, 0xbcu + (u32) a2 * 4u,
               DS_FIELD_R(u32, a0, 0xbcu + (u32) a2 * 4u) + 1u);
    DS_FIELD_W(u32, a0, 0xccu + (u32) a1 * 4u,
               DS_FIELD_R(u32, a0, 0xccu + (u32) a1 * 4u) + 1u);
}
