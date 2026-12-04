/* Converted from lsw2-cpp (func_0201c858) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0201c858(ds_ptr arg0_va, s32 arg1, u16 arg2) {
    ds_ptr ip;
    u16 old;
    u32 mask;

    ip = arg0_va + ((u32)arg1 << 1);
    if (arg2 == DS_FIELD_R(u16, ip, 2)) {
        return;
    }
    DS_FIELD_W(u16, ip, 2, arg2);
    old  = DS_FIELD_R(u16, arg0_va, 0);
    mask = 1u << ((u32)arg1 & 0x1FU);
    if (arg2 == 0xFFFF) {
        DS_FIELD_W(u16, arg0_va, 0, (u16)(old & ~mask));
        return;
    }
    DS_FIELD_W(u16, arg0_va, 0, (u16)(old | mask));
}
