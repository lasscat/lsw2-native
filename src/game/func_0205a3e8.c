/* Converted from lsw2-cpp (func_0205a3e8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    ds_ptr pixels;
    u16 width;
    u16 height;
    u8 frames;
    u8 unk9;
    u8 padA[2];
    s32 format;
} Image;

typedef struct {
    u8 pad0[6];
    u16 count;
    u8 pad8[2];
    u8 index;
    u8 num;
    u16 offsets[1];
} ResHeader;

typedef struct {
    u8 b[4];
} Bytes4;

typedef union {
    Bytes4 raw;
    struct {
        u32 pad : 18;
        u32 size1 : 2;
        u32 size0 : 2;
    } bits;
} Attr;

static inline u8 *res_block(ResHeader *h, s32 i) {
    return (u8 *) h->offsets + h->offsets[i];
}

/*
 * Rebuilds self's pixel buffer from resource ids[1] (header) and ids[0]
 * (packed frame data): frees the old buffer, reads the size class from the
 * header's attribute word, looks the dimensions up with func_0201aaf4,
 * allocates width*height/2 bytes (4bpp) per frame (all frames when mode is
 * 1), then unpacks each frame into a scratch buffer and copies it in 8x8
 * tiles (func_0205a3b0) to a linear row-major layout of width/4 halfwords.
 */
void func_0205a3e8(ds_ptr self_va, ds_ptr ids_va, s32 mode) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr dims_va = ds_stack_alloc(2u);
    u8 *dims = DS_PTR(u8, dims_va);
    Image *self = (self_va != 0u) ? DS_PTR(Image, self_va) : NULL;
    u16 *ids = (ids_va != 0u) ? DS_PTR(u16, ids_va) : NULL;
    s32 count;
    ds_ptr hdr_va;
    ResHeader *hdr;
    Attr attr;
    u32 half;
    u32 size;
    ds_ptr tmp_va;
    s32 tilesX;
    s32 tilesY;
    s32 i;
    s32 y;
    s32 w;
    s32 x;
    s32 tile;

    /* ARM bl order: a114, e860, ab44(ids[1]), 1aaf4, e818 x2, then per frame
     * ab44(ids[0]), 59efc, 5a3b0, and finally e860(tmp). */
    func_0205a114(self_va);
    func_0205e860((s32) self->pixels);
    count = 1;
    hdr_va = func_0205ab44(ids[1]);
    hdr = DS_PTR(ResHeader, hdr_va);
    {
        /* 4-byte attribute word: block 0, past the 0xA-byte head and
           num 6-byte records, then index 2-byte steps; copied bytewise
           because the source is only byte aligned. */
        u8 *p;
        u8 *d;
        d = (u8 *) &attr;
        p = res_block(hdr, 0);
        p += 0xA;
        p = p + hdr->num * 6 + hdr->index * 2;
        d[0] = p[0];
        d[1] = p[1];
        d[2] = p[2];
        d[3] = p[3];
    }
    func_0201aaf4((s32) attr.bits.size0, (s32) attr.bits.size1, dims_va);
    half         = (u32) (((u32) dims[0] * (u32) dims[1]) / 2u);
    self->width  = dims[0];
    self->height = dims[1];
    self->format = 3;
    size         = half;
    if (mode == 1) {
        /* mode 1: allocate every frame listed in the header */
        count        = hdr->count;
        size         = half * (u32) count;
        self->frames = (u8) count;
    }
    self->pixels = func_0205e818(size, 3u, 4);
    tmp_va       = func_0205e818(half, 3u, 4);
    tilesX       = self->width / 8u;
    tilesY       = self->height / 8u;
    w            = self->width;
    for (i = 0; i < count; i++) {
        u8 *frame = res_block(hdr, i);
        ds_ptr src_base_va;
        ds_ptr src_va;

        src_base_va = func_0205ab44(ids[0]);
        src_va = src_base_va + (u32) * (u16 *) (frame + 4);
        func_02059efc(src_va, tmp_va);
        tile = 0;
        for (y = 0; y < tilesY; y++) {
            for (x = 0; x < tilesX; x++) {
                ds_ptr elem_va = (u32) self->pixels
                               + (u32) (half / 2u) * (u32) i * (u32) sizeof(u16)
                               + (u32) (x * 2 + y * (w / 4) * 8) * (u32) sizeof(u16);
                func_0205a3b0(tmp_va, tile, elem_va, w / 4);
                tile++;
            }
        }
    }
    func_0205e860((s32) tmp_va);
    ds_stack_restore(mark);
}
