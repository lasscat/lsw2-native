/* Converted from lsw2-cpp (func_020b8b1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020b8b1c(s32 x, s32 y) {
    s32 a, b;
    s32 t;
    s32 c, d;
    s64 v;

    if (y == 0) {
        return x;
    }
    if (DS_FIELD_R(u8, DS_GLOBAL(ds_ptr, data_0210daf0), 0x2d) & 8) {
        if (y > 0) {
            if (y > 0x3ff) {
                y = 0x3ff;
            }
            a = DS_PTR(s32, DS_PTR(ds_ptr, DS_ADDR(data_0210098c))[1])[y >> 2];
            b = DS_PTR(s32, DS_PTR(ds_ptr, DS_ADDR(data_0210098c))[0])[y & 3];
            a = (x / 64) * (a / 64) / 16 / 64;
            return a * (b / 64) / 16;
        } else if (y >= 0) {
            return x;
        } else {
            y = -y;
            if (y > 0x3ff) {
                y = 0x3ff;
            }
            c = DS_PTR(u16, DS_ADDR(data_020f7c08))[y >> 2];
            d = DS_PTR(u16, DS_ADDR(data_020f79c8))[y & 3];
            t = (x / 64) * (c / 64) / 16 / 64;
            return t * (d / 64) / 16;
        }
    }
    v = 0xda7600 - (s64) y * (u32) x;
    if (v <= 0) {
        return 0x3fff800;
    }
    DS_MMIO_W16(0x04000280, 2);
    DS_MMIO_W32(0x04000280u + 0x10, (u32) ((s64) (u32) x * 0xda7600));
    DS_MMIO_W32(0x04000280u + 0x14, (u32) (((s64) (u32) x * 0xda7600) >> 32));
    DS_MMIO_W32(0x04000280u + 0x18, (u32) v);
    DS_MMIO_W32(0x04000280u + 0x1C, (u32) (v >> 32));
    do {
    } while (DS_MMIO_R16(0x04000280) & 0x8000);
    return DS_MMIO_R32(0x040002a0u);
}
