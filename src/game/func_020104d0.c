/* Converted from lsw2-cpp (func_020104d0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr f0;} Reg0;

void func_020104d0(s32 a0) {
    ds_ptr p_va;
    s32 v;
    s32 m;
    s32 v1;
    s32 v2;
    s32 v3;

    p_va = DS_GLOBAL(Reg0, data_02102900).f0;
    v = (p_va != 0u) ? DS_FIELD_R(s32, p_va, 4) : 0;
    if (v != 4) {
        return;
    }
    if ((DS_FIELD_R(u16, a0, 0xc) & 0x7e) == 0) {
        return;
    }

    DS_FIELD_R(u16, a0, 0x1a8) &= ~0xc;
    DS_MMIO_W32(DS_REG_MTX_PUSH, 0);

    if (DS_FIELD_R(u8, a0, 0xd0) != 0) {
        DS_FIELD_W(u8, a0, 0xd1, 1);
        DS_FIELD_W(u8, a0, 0xd0, 0);
        func_01ffa6f8(a0 + 0x8c, a0 + 0xc8);
    }
    G3_MultMtx43(a0 + 0x8c);

    m                           = DS_FIELD_R(s32, a0, 0x1a4);
    v1                          = (s32) (((s64) m * DS_FIELD_R(s32, a0, 0xc4) + 0x800) >> 12);
    v2                          = (s32) (((s64) m * DS_FIELD_R(s32, a0, 0xc0) + 0x800) >> 12);
    v3                          = (s32) (((s64) m * DS_FIELD_R(s32, a0, 0xbc) + 0x800) >> 12);
    DS_MMIO_W32(0x0400046cu, v3);
    DS_MMIO_W32(0x0400046cu, v2);
    DS_MMIO_W32(0x0400046cu, v1);
    DS_MMIO_W32(0x040004a4u, 0x30c1);
    DS_MMIO_W32(0x04000500u, 0);
    DS_MMIO_W32(0x04000504u, 0);
    DS_MMIO_W32(0x040005c0u, DS_FIELD_R(s32, a0, 0x198));
    DS_MMIO_W32(0x040005c0u, DS_FIELD_R(s32, a0, 0x19c));
    DS_MMIO_W32(0x040005c0u, DS_FIELD_R(s32, a0, 0x1a0));
    DS_MMIO_W32(DS_REG_MTX_POP, 1);

    DS_FIELD_R(u16, a0, 0x1a8) |= 4;
}
