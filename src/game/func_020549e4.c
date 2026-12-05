/* Converted from lsw2-cpp (func_020549e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * func_020549e4: load one indexed graphics resource and return its size.
 *
 * Evidence from the callees:
 *   - func_0205ab58(id) looks up the resource header (id 0xffff = none: the
 *     result is cleared to {0, 0} and nothing is loaded).
 *   - func_02054db8(header) maps the 2-bit header class to a leading block of
 *     0x200, 0x20 or 0 bytes; func_02054da8(header) returns the data after the
 *     2-byte header. With FLAG_FULL_BANK the bank step is 0x100 entries,
 *     otherwise 0x10, matching 0x200/0x20 bytes of u16 entries, so the leading
 *     block is handled first by func_02054954 (entry count = bytes >> 1,
 *     capped by max_count) unless FLAG_SKIP_LEAD is set or the block is empty.
 *   - The rest of the data is handled per header kind:
 *       kind 1:    func_02054858 (unless FLAG_SKIP_KIND1);
 *       kind 2, 6: size from func_02054674 (full load) or func_02054178 (only read
 *                  the packed size, FLAG_SIZE_ONLY), step past that block
 *                  (func_02054194), then fall into kind 4 (kind 2 sets
 *                  FLAG_SKIP_TAIL);
 *       kind 4:    func_02054900 (unless FLAG_SKIP_TAIL).
 *   - vram_select reaches the callees' (vram_select << 21) + 0x06000000 base.
 *   - The result is the size returned by the kind's callee (20.12 fixed point,
 *     x and y), or {0, 0}.
 */

typedef struct {
    s32 x;
    s32 y;} Pair;

typedef struct {
    u8 x;
    u8 y;
    u8 cols;
    u8 rows;} P4;

typedef struct {
    u16 f0 : 2;
    u16 c : 4;
    u16 f6 : 2;
    u16 d : 5;
    u16 f13 : 1;
    u16 e : 2;} Info;

typedef union {
    u16 raw;
    Info bits;} InfoU;

typedef struct {
    u16 f0 : 2;
    u16 kind : 3;
    u16 b : 2;
    u16 f7 : 5;
    u16 n : 4;} TileHdr;

typedef struct {
    ds_ptr ptr;} UnkCursor;

enum {
    ID_NONE            = 0xffff,
    DEFAULT_MAX_COUNT  = 0x100,
    FULL_BANK_ENTRIES  = 0x100,
    SMALL_BANK_ENTRIES = 0x10,
    PACKED_SIZE_BYTES  = 4,
};

enum {
    FLAG_SKIP_LEAD  = 0x1,
    FLAG_SIZE_ONLY  = 0x2,
    FLAG_SKIP_TAIL  = 0x4,
    FLAG_SKIP_KIND1 = 0x8,
    FLAG_10         = 0x10,
    FLAG_20         = 0x20,
    FLAG_FULL_BANK  = 0x40,
    FLAG_80         = 0x80,
    FLAG_100        = 0x100,
};

static inline void pair_clear(Pair *p) {
    p->x = 0;
    p->y = 0;
}

void func_020549e4(ds_ptr out_va, u32 vram_select, s32 info, u32 id, u32 flags, u32 s74, s32 s78, s32 s7c, s32 s80, s32 max_count, ds_ptr hdr_va, s32 p) {
    Pair *out = (out_va != 0u) ? DS_PTR(Pair, out_va) : NULL;
    s16 *hdr = (hdr_va != 0u) ? DS_PTR(s16, hdr_va) : NULL;
    InfoU iu;
    ds_ptr header;
    TileHdr *hdrp;
    ds_ptr mark;
    ds_ptr k1_va;
    ds_ptr dr_va;
    ds_ptr pk_va;
    ds_ptr hh_va;
    Pair *k1;
    Pair *dr;
    Pair *pk;
    s16 *hh;
    ds_ptr data;
    Pair result;
    s32 bank_offset;
    s32 lead_bytes;

    iu.raw = (u16) info;
    if (id == ID_NONE) {
        pair_clear(out);
        return;
    }
    if (max_count <= 0) {
        max_count = DEFAULT_MAX_COUNT;
    }
    mark  = ds_stack_mark();
    k1_va = ds_stack_alloc(sizeof(Pair));
    dr_va = ds_stack_alloc(sizeof(Pair));
    pk_va = ds_stack_alloc(sizeof(Pair));
    hh_va = ds_stack_alloc(2 * sizeof(s16));
    k1 = DS_PTR(Pair, k1_va);
    dr = DS_PTR(Pair, dr_va);
    pk = DS_PTR(Pair, pk_va);
    hh = DS_PTR(s16, hh_va);
    header = func_0205ab58((u16) id);
    hdrp   = DS_PTR(TileHdr, header);
    bank_offset = hdrp->n * ((flags & FLAG_FULL_BANK) ? FULL_BANK_ENTRIES : SMALL_BANK_ENTRIES);
    s80 += bank_offset;
    s7c += bank_offset;
    lead_bytes = func_02054db8(header);
    if (lead_bytes == 0) {
        flags |= FLAG_SKIP_LEAD;
    }
    if (!(flags & FLAG_SKIP_LEAD)) {
        func_02054954((s32) header, lead_bytes >> 1, max_count, (flags & FLAG_FULL_BANK) ? 1 : 0, s78, s7c, s80, (s32) vram_select);
    }
    data     = (ds_ptr)(func_02054da8((s32) header) + lead_bytes);
    result.x = 0;
    result.y = 0;
    switch (hdrp->kind) {
        case 1:
            if (!(flags & FLAG_SKIP_KIND1)) {
                func_02054858(k1_va, data, vram_select);
                result.x = k1->x;
                result.y = k1->y;
            }
            break;
        case 2:
            flags |= FLAG_SKIP_TAIL;
        case 6:
            if (!(flags & FLAG_SIZE_ONLY)) {
                s32 add2;
                s32 mode;
                if (flags & FLAG_100) {
                    add2 = (flags & FLAG_FULL_BANK) ? s7c >> 8 : s7c >> 4;
                } else {
                    add2 = 0;
                }
                hh[0] = hdr[0];
                hh[1] = hdr[1];
                if (flags & FLAG_80) {
                    mode = 2;
                } else if (flags & FLAG_10) {
                    mode = 1;
                } else {
                    mode = 0;
                }
                func_02054674(dr_va, data, iu.bits.d, iu.bits.e, mode, p, hh_va, s74, (u32) add2, vram_select);
                result.x = dr->x;
                result.y = dr->y;
            } else {
                func_02054178(pk_va, data);
                result.x = pk->x;
                result.y = pk->y;
            }
            data = (ds_ptr)(data + (ds_ptr)(func_02054194(data, (flags & FLAG_10) ? 1 : 0) + PACKED_SIZE_BYTES));
        case 4:
            if (!(flags & FLAG_SKIP_TAIL)) {
                func_02054900(data, iu.bits.c, s74, (flags & FLAG_20) ? 1 : 0, hdrp->b, vram_select);
            }
            break;
    }
    pair_clear(out);
    out->x = result.x;
    out->y = result.y;
    ds_stack_restore(mark);
}
