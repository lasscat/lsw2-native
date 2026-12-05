/* Converted from lsw2-cpp (func_02074d1c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad[0x14];
    Vec3 pos;
    s32 radius;} Ent;

typedef struct {
    ds_ptr ents;
    u32 count;} EntList;

typedef struct {
    ds_ptr list;
    Vec3 pos;
    u32 bits[4];
    ds_ptr best;} Finder;

typedef struct {
    ds_ptr words;
    u32 idx;} BitRef;

enum {
    FX_SHIFT        = 12,         /* fx32 is 20.12 fixed point */
    FX_FRAC_MASK    = 0xfff,
    FX_WHOLE_MASK   = -0x1000,
    BITSET_BITS     = 0x80,       /* bits[4] holds 128 flags; test/set abort past it */
    REG_SQRTCNT     = 0x040002b0, /* DS hardware square-root unit */
    REG_SQRT_RESULT = 0x040002b4,
    REG_SQRT_PARAM  = 0x040002b8,
    SQRTCNT_BUSY    = 0x8000,
};

/* Clears an fx out slot; every caller overwrites it at once. */
static inline s32 *fx_zero(s32 *p) {
    if (p) { // FAKE: always-true null test (p is a stack temp); splits the block so the zero is made after the add
        *p = 0; // FAKE: dead store; its zero is what mwcc builds -0x1000 from (mov #0; sub #0x1000)
    }
    return p;
}

static inline const s32 *snap(s32 *out, const s32 *p) {
    if (*p < 0) {
        s32 t         = *p + FX_FRAC_MASK;
        *fx_zero(out) = t & FX_WHOLE_MASK;
        return out;
    }
    *fx_zero(out) = *p & FX_WHOLE_MASK;
    return out;
}

static inline const s32 *snapz(s32 *out, const s32 *p) {
    if (*p < 0) {
        s32 t         = *p + FX_FRAC_MASK;
        *fx_zero(out) = t & FX_WHOLE_MASK;
        return out;
    }
    *out = *p & FX_WHOLE_MASK; // FAKE: snapz = snap without fx_zero on this path; z's positive path needs no dead zero
    return out;
}

static inline Vec3 *vec_sub(Vec3 *o, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    o->x  = x;
    o->y  = y;
    o->z  = z;
    return o;
}

static inline s32 whole_sq(const s32 *p) {
    s32 w = *p >> FX_SHIFT;
    return w * w;
}

static inline s32 len_sq(const Vec3 *v) {
    s32 ty, tx, tz;
    return whole_sq(snap(&tx, &v->x)) + whole_sq(snap(&ty, &v->y)) + whole_sq(snapz(&tz, &v->z));
}

/* The bitset base is a ds_ptr (DS virtual address); translate only at the access. */
static inline BitRef *bit_ref(BitRef *r, ds_ptr bits, u32 idx) {
    r->words = bits;
    r->idx   = idx;
    return r;
}

static inline int bitset_test(ds_ptr bits, u32 pos) {
    if (pos >= BITSET_BITS) {
        func_020e0ad4(DS_ADDR(data_020fecac));
        ds_abort();
    }
    return func_0207567c(bits, pos);
}

static inline void bitset_set(ds_ptr bits, u32 pos, s32 val) {
    if (pos >= BITSET_BITS) {
        func_020e0ad4(DS_ADDR(data_020fec88));
        ds_abort();
    }
    func_02075614(bits, pos, val);
}

static inline BitRef *bitref_assign2(BitRef *r, s32 val) {
    bitset_set(r->words, r->idx, val);
    return r;
}

/* Picks the entry of self->list nearest to self->pos that is not yet flagged in self->bits.
 * Distance = hardware sqrt of the sum of squared whole-unit offsets (each truncated toward
 * zero), minus the entry's whole-unit radius. The winner is flagged and stored in self->best
 * (NULL when none is left); func_02027124 calls this to step its candidate iterator. */
ds_ptr func_02074d1c(ds_ptr self_va) {
    Finder *self = (self_va != 0u) ? DS_PTR(Finder, self_va) : NULL;
    ds_ptr bits  = ds_host_to_va((const void *)self->bits);
    EntList *list = DS_PTR(EntList, self->list);
    s32 i;
    ds_ptr best_va;
    s32 best_d;
    u32 best_idx;
    best_va = 0;
    best_d = 0x7fffffff;

    for (i = 0; i < (s32)list->count; i++) {
        ds_ptr e_va;
        Ent *e;
        Vec3 d;
        s32 sum;
        if (bitset_test(bits, (u32)i)) {
            continue;
        }
        /* ents is an array of 32-bit DS pointers: ldr r1,[r0,r5,lsl #2] */
        e_va = DS_PTR(ds_ptr, list->ents)[i];
        if (e_va == 0u) {
            continue;
        }
        e = DS_PTR(Ent, e_va);
        {
            const Vec3 *pv = vec_sub(&d, &e->pos, &self->pos);
            sum            = len_sq(pv);
        }
        /* strh ip,[r3] (SQRTCNT=0); str r0,[r3,#8] (SQRT_PARAM=sum);
         * ldrh r0,[r3] busy poll; ldrh r2,[0x040002b4] (SQRT_RESULT). */
        DS_MMIO_W16(REG_SQRTCNT, 0);
        DS_MMIO_W32(REG_SQRT_PARAM, (u32)sum);
        while (DS_MMIO_R16(REG_SQRTCNT) & SQRTCNT_BUSY) {
        }
        {
            s32 m = (s32)DS_MMIO_R16(REG_SQRT_RESULT) - (e->radius >> FX_SHIFT);
            if (m < best_d) {
                best_d   = m;
                best_va  = e_va;
                best_idx = (u32)i;
            }
        }
    }
    if (best_va != 0u) {
        BitRef r;
        bitref_assign2(bit_ref(&r, bits, best_idx), 1);
    }
    self->best = best_va;
    return self_va;
}
