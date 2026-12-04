/* Converted from lsw2-cpp (func_02060cd0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02060cd0(ds_ptr arg0, u32 arg1, u32 arg2) {
    ds_ptr p;
    u32 v;

    if (arg1 == 0xFF) {
        return;
    }
    if ((DS_FIELD_R(u32, arg0, 0x8) & 0x80000) == 0x80000) {
        func_02060e6c(arg0);
    }
    p                            = DS_ADDR(data_021041c1) + arg2 * 0x84;
    v                            = DS_FIELD_R(u32, arg0, 0x14);
    DS_FIELD_W(u32, arg0, 0x14, (v & ~0xF000u) | ((u16) (arg1 << 12)));
    DS_PTR(u8, p)[arg1 * 8]++;
    v                           = DS_FIELD_R(u32, arg0, 0x8);
    DS_FIELD_W(u32, arg0, 0x8, v | 0x80000);
}
