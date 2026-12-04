/* Converted from lsw2-cpp (func_0208c638) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0208c638(s32 a0, s32 a1, s32 a2) {
    s32 v;
    u32 mask;
    s32 index;
    ds_ptr table;

    v     = (s32)((u32)a1 * 11u + (u32)a2);
    mask  = 1U << ((u32)v & 0x1FU);
    index = v >> 5;
    table = (ds_ptr)a0;
    DS_FIELD_W(u32, table, ((u32)index) << 2,
               DS_FIELD_R(u32, table, ((u32)index) << 2) & ~mask);
    DS_FIELD_W(u32, table, ((u32)index) << 2,
               DS_FIELD_R(u32, table, ((u32)index) << 2) | mask);
    DS_FIELD_W(u8, table, 0x19, DS_FIELD_R(u8, table, 0x19) + 1);
}
