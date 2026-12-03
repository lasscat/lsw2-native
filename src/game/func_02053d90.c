/* Converted from lsw2-cpp (func_02053d90) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02053d90(ds_ptr arg0) {
    s32 bank;
    s32 i;
    u32 base;

    bank = DS_FIELD_R(s32, arg0, 0);
    if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
        DS_FIELD_W(u8, arg0, 0x1C, 0xf);
        bank                        = 0;
    }
    base = 0x04000000u + ((u32)bank << 12);
    if (DS_FIELD_R(u8, arg0, 0x1C) & 1) {
        DS_MMIO_W32(base, DS_FIELD_R(s32, arg0, 4));
    }
    if (DS_FIELD_R(u8, arg0, 0x1C) & 2) {
        if (DS_GLOBAL(s32, data_027e02a8) & 0x200) {
            if (!((DS_MMIO_R16(DS_REG_POWCNT1) & 0x8000) >> 15)) {
                DS_MMIO_W32(0x0400006Cu, DS_FIELD_R(u16, DS_ADDR(data_02101b78), 0x28));
                DS_MMIO_W32(0x0400106Cu, DS_FIELD_R(u16, DS_ADDR(data_02101b78), 0x8));
            } else {
                DS_MMIO_W32(0x0400006Cu, DS_FIELD_R(u16, DS_ADDR(data_02101b78), 0x8));
                DS_MMIO_W32(0x0400106Cu, DS_FIELD_R(u16, DS_ADDR(data_02101b78), 0x28));
            }
        } else {
            DS_MMIO_W32(base + 0x6Cu, DS_FIELD_R(u16, arg0, 8));
        }
    }
    if (DS_FIELD_R(u8, arg0, 0x1C) & 4) {
        DS_MMIO_W16(base + 0x50u, DS_FIELD_R(u16, arg0, 0xA));
        DS_MMIO_W16(base + 0x54u, DS_FIELD_R(u16, arg0, 0xC));
        DS_MMIO_W16(base + 0x52u, DS_FIELD_R(u16, arg0, 0xE));
    }
    if (DS_FIELD_R(u8, arg0, 0x1C) & 8) {
        DS_MMIO_W16(base + 0x48u, DS_FIELD_R(u16, arg0, 0x18));
        DS_MMIO_W16(base + 0x4Au, DS_FIELD_R(u16, arg0, 0x1A));
        DS_MMIO_W16(base + 0x40u, DS_FIELD_R(u16, arg0, 0x10));
        DS_MMIO_W16(base + 0x42u, DS_FIELD_R(u16, arg0, 0x12));
        DS_MMIO_W16(base + 0x44u, DS_FIELD_R(u16, arg0, 0x14));
        DS_MMIO_W16(base + 0x46u, DS_FIELD_R(u16, arg0, 0x16));
    }
    DS_FIELD_W(u8, arg0, 0x1C, 0);
    for (i = 0; i < 4; i++) {
        func_02053398(DS_FIELD_R(s32, arg0, 0), i);
    }
}
