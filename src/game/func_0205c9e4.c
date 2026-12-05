/* Converted from lsw2-cpp (func_0205c9e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205c9e4(ds_ptr a0, ds_ptr a1_va, ds_ptr a2) {
    ds_ptr p;
    s32 idx = (s32) DS_FIELD_R(u8, a1_va, 0xF) - 2;
    u32 slot = (u32) idx * 4u;

    if (DS_FIELD_R(ds_ptr, a0, slot) == 0u) {
        p = func_0205e824(0x34);
        if (p != 0u) {
            DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fcd18));
            DS_FIELD_W(ds_ptr, p, 0x04, 0u);
            DS_FIELD_W(s32, p, 0x08, 0);
            DS_FIELD_W(s32, p, 0x0C, 0);
            DS_FIELD_W(s32, p, 0x10, 0);
            DS_FIELD_W(s32, p, 0x14, 0);
            DS_FIELD_W(s32, p, 0x18, 0);
            DS_FIELD_W(s32, p, 0x1C, 0);
            DS_FIELD_W(s32, p, 0x20, 0);
            func_0200af88(p + 0x24, (s8) (DS_FIELD_R(s32, p, 0x20) - 1));
            DS_FIELD_W(s8, p, 0x25, -1);
            DS_FIELD_W(u8, p, 0x26, 0);
            DS_FIELD_W(ds_ptr, p, 0x00, DS_ADDR(data_020fe4a8));
            DS_FIELD_W(u16, p, 0x28, 0);
            DS_FIELD_W(u16, p, 0x2A, 0);
            DS_FIELD_W(u16, p, 0x2C, 0);
            DS_FIELD_W(s32, p, 0x30, 0);
            DS_FIELD_W(s8, p, 0x25, 0);
        }
        DS_FIELD_W(ds_ptr, a0, slot, p);
    }
    func_0205ca98(a0, a1_va, a2);
}
