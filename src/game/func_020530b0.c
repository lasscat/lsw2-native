/* Converted from lsw2-cpp (func_020530b0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 low : 7;
    u16 skip : 1;
    u16 row : 5;
    u16 pad : 1;
    u16 size : 2;
} TileInfo;

typedef union {
    u16 raw;
    TileInfo bits;
} TileInfoBits;

void func_020530b0(s32 a, s32 b, s32 c, s32 info, u8 mode) {
    s32 bank;
    u32 len;
    TileInfoBits ti;

    ti.raw = (u16)info;

    if (DS_GLOBAL(u32, data_027e02a8) & 0x200u) {
        bank = 0;
    } else {
        bank = c;
    }
    func_02053010(info, mode, a, b, c);
    if (!ti.bits.skip) {
        a |= (b >> 4) << 12;
    }
    if (mode) {
        switch (ti.bits.size) {
            case 0:
                len = 0x200;
                break;
            case 1:
                len = 0x800;
                break;
            case 2:
                len = 0x2000;
                break;
            case 3:
                len = 0x8000;
                break;
        }
    } else {
        switch (ti.bits.size) {
            case 0:
                len = 0x800;
                break;
            case 1:
            case 2:
                len = 0x1000;
                break;
            case 3:
                len = 0x2000;
                break;
        }
    }
    MI_DmaFill16(3,
                 (ds_ptr)((u32)0x06000000u + (u32)bank * 0x200000u + (u32)ti.bits.row * 0x800u),
                 (u16)a, len);
}
