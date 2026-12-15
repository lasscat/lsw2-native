/* Converted from lsw2-cpp (func_020647ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void game_touch_record_history(ds_ptr arg0) {
    if (DS_FIELD_R(u16, arg0, 0x2E) != 0 && DS_FIELD_R(u16, arg0, 0x30) == 0) {
        DS_FIELD_W(u8, arg0, 0x54, 1);
        DS_FIELD_R(u8, arg0, 0x55) += 1;
        {
            u8 b                                                 = DS_FIELD_R(u8, arg0, 0x55);
            DS_MMIO_W16(0x04000280, 0);
            DS_MMIO_W32(0x04000280u + 0x10, b);
        }
        DS_MMIO_W32(0x04000280u + 0x18, 5);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {
        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        DS_FIELD_W(u8, arg0, 0x55, DS_MMIO_R32(0x040002A8u));
        DS_FIELD_W(u8, arg0 + DS_FIELD_R(u8, arg0, 0x55) * 2, 0x4A, DS_FIELD_R(u16, arg0, 0x2A));
        DS_FIELD_W(u8, arg0 + DS_FIELD_R(u8, arg0, 0x55) * 2, 0x4B, DS_FIELD_R(u16, arg0, 0x2C));
        return;
    }
    {
        DS_FIELD_W(u8, arg0, 0x54, 0);
        DS_FIELD_R(u8, arg0, 0x55) += 1;
        {
            u8 b                                                 = DS_FIELD_R(u8, arg0, 0x55);
            DS_MMIO_W16(0x04000280, 0);
            DS_MMIO_W32(0x04000280u + 0x10, b);
        }
        DS_MMIO_W32(0x04000280u + 0x18, 5);
        DS_MMIO_W32(0x04000280u + 0x1C, 0);
        do {
        } while (DS_MMIO_R16(0x04000280) & 0x8000);
        DS_FIELD_W(u8, arg0, 0x55, DS_MMIO_R32(0x040002A8u));
        DS_FIELD_W(u8, arg0 + DS_FIELD_R(u8, arg0, 0x55) * 2, 0x4A, 0xFF);
        DS_FIELD_W(u8, arg0 + DS_FIELD_R(u8, arg0, 0x55) * 2, 0x4B, 0xFF);
    }
}
