/* Converted from lsw2-cpp (func_02074c7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02074c7c(ds_ptr base, s32 index, s32 clear) {
    ds_ptr p_va = (u32)base + 2u;
    u32 off     = (u32)index * 2u;
    u8 value;

    if (clear) {
        value = DS_FIELD_R(u8, p_va, off) & (u8)~0x40;
    } else {
        value = DS_FIELD_R(u8, p_va, off) | 0x40;
    }
    DS_FIELD_W(u8, p_va, off, value);
}
