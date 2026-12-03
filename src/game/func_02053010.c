/* Converted from lsw2-cpp (func_02053010) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* TileInfo is passed by value as one (low 16 bits of the) s32 register.
 * ARM loads it with ldrh: wide = bit 7, base = bits 2..5. */
void func_02053010(s32 info, u8 mode, s32 a, s32 b, s32 c) {
    u32 bits = (u32) info & 0xffffu;
    s32 wide = (s32) ((bits >> 7) & 1u);
    s32 base = (s32) ((bits >> 2) & 0xfu);
    s32 bank;
    s32 len;
    s32 t;
    u32 dst;

    if (DS_GLOBAL(u32, data_027e02a8) & 0x200) {
        bank = 0;
    } else {
        bank = c;
    }
    if (mode) {
        len = 0x40;
    } else {
        len = (wide + 1) * 0x20;
    }
    dst = 0x6000000 + bank * 0x200000 + base * 0x4000 + len * a;
    if (wide) {
        t = b & 0xff;
        b = t + (t << 8);
    } else {
        t = b & 0xf;
        b = t + ((t << 12) + (t << 8) + (t << 4));
    }
    func_0205e624(dst, (u32) b, (u32) len);
}
