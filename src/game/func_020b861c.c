/* Converted from lsw2-cpp (func_020b861c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020b861c (108 bytes).
 * Walks the 16 records of the tile table backwards and ORs a 2 bit flag into
 * every record whose type byte matches the byte table of the current glyph.
 */
typedef struct {
    u8 flag : 2;
    u8 rest : 6;} TileFlags;

void func_020b861c(s32 arg0) {
    s32 i;
    u8 *p = DS_PTR(u8, DS_ADDR(data_0210dc2f));
    s32 off;

    for (i = 15, off = 0x1e0; i >= 0; i--) {
        u8 *base = DS_PTR(u8, DS_GLOBAL(ds_ptr, data_0210daf0));
        if (base[0x39] == p[4]) {
            u8 *row      = base + 0x4cd;
            TileFlags *t = (TileFlags *) &row[off];
            t->flag |= arg0;
        }
        p -= 1;
        off -= 0x20;
    }
}
