/* Converted from lsw2-cpp (func_02068e34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Cell {
    u32 pad : 18;
    u32 col : 2;
    u32 row : 2;
    u32 rest : 10;} Cell;

typedef struct Size {
    u8 w;
    u8 h;} Size;

enum {
    TILE_BYTES      = 0x20,
    MAP_ROW_BYTES   = 0x40,
    MAP_ROW_ENTRIES = 0x20
};

/*
 * Picks a 4-byte cell from the header returned for res[1] (bits 18-21 give the
 * dim[] lookup in func_0201aaf4), passes the res[0] data at the header's u16
 * offset (base + 4) to func_02059efc with the func_02053b50 buffer at
 * tile * TILE_BYTES, passes res[2] with pal * 16 and 16 to func_02055b04, then
 * fills (w / 8) x (h / 8) halfword entries of the func_02053b14 map at
 * (x / 8, y / 8) with tile + (pal << 12), counting up.
 * Returns (w * h / 2) / TILE_BYTES; func_0207d094 and func_0207e8ac add it to
 * the tile index they passed in.
 */
u32 func_02068e34(s32 tile, s32 x, s32 y, s32 pal, ds_ptr vram_va, ds_ptr res_va, s32 mode) {
    s32 *vram = (vram_va != 0u) ? DS_PTR(s32, vram_va) : NULL;
    u16 *res = (res_va != 0u) ? DS_PTR(u16, res_va) : NULL;
    u8 *s;
    u8 *src;
    u8 *base;
    u16 *dst;
    ds_ptr data_va;
    u8 *p;
    int i;
    u8 *d;
    ds_ptr off_va;
    ds_ptr vd_va;
    u16 t;
    Cell cell;
    int area;
    u16 w;
    u16 h;
    u16 *row;
    u32 j;
    ds_ptr mark;
    ds_ptr dim_va;
    u8 *dim;

    mark  = ds_stack_mark();
    dim_va = ds_stack_alloc(2u);
    dim   = DS_PTR(u8, dim_va);

    p    = DS_PTR(u8, func_0205ab44(res[1]));
    base = p + 12;
    base += *(u16 *) (p + 12);
    d    = (u8 *) &cell;
    src  = base + 10 + p[0xb] * 6;
    s    = src + p[0xa] * 2;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    func_0201aaf4(cell.row, cell.col, dim_va);
    data_va = func_0205ab44(res[0]);
    area = (dim[0] * dim[1]) / 2;
    off_va  = (ds_ptr)((u32)data_va + (u32)*(u16 *) (base + 4));
    w    = dim[0];
    h    = dim[1];
    vd_va = (ds_ptr)((u32)func_02053b50(vram_va) + (u32)tile * (u32)TILE_BYTES);
    func_02059efc(off_va, vd_va);
    func_02055b04(res[2], pal << 4, 0x10, mode == 2 ? *vram : mode);
    dst = DS_PTR(u16, (u32)func_02053b14(vram_va) + (u32)(y / 8) * (u32)MAP_ROW_BYTES) + x / 8;
    t   = tile + (pal << 12);
    for (i = 0; i < (u32) h / 8; i++) {
        row = &dst[i * MAP_ROW_ENTRIES];
        for (j = 0; j < (u32) w / 8; j++) {
            row[j] = t;
            t++;
        }
    }
    ds_stack_restore(mark);
    return (u32) area / TILE_BYTES;
}
