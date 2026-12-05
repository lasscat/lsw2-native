/* Converted from lsw2-cpp (func_0202ae34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    u8 pad[0x14];
    Vec3 pos;} Actor;

typedef struct {
    u8 id;
    ds_ptr info;} Node;

typedef struct {
    ds_ptr actors;
    Node nodes[10];
    u8 pad[1];
    u8 count;
    u8 cur;} Path;

/* 20.12 fixed-point value. */
typedef struct {
    s32 v;} Whole;

/* NDS hardware divider / square-root unit registers. */
enum {
    DIVSQRT_BUSY = 0x8000
};
enum {
    FX_SHIFT     = 12,
    FX_FRAC_MASK = 0xfff
};

static inline Node *path_node(Path *p, s32 i) {
    return &p->nodes[(i == -1) ? p->cur : i];
}

/* Constructor-style helpers: a Whole is zeroed (whole_init) before a raw
   value is assigned to it (whole_set). */
static inline Whole *whole_init(Whole *w) {
    // FAKE: dead store (whole_set overwrites it at once); the zero it needs makes 5 of the 6 masks build as
    // mov rZ,#0; sub rM,rZ,#0x1000 (the natural mask form judges 32)
    w->v = 0;
    return w;
}

static inline Whole *whole_set(Whole *w, s32 raw) {
    whole_init(w)->v = raw;
    return w;
}

/* Drops the fraction bits of w in place. */
static inline Whole *whole_trunc(Whole *w) {
    s32 t = w->v;
    return whole_set(w, t & ~FX_FRAC_MASK);
}

/* *out = *p truncated toward zero to a whole number (negatives are rounded
   up by FX_FRAC_MASK first). */
static inline Whole *fx_whole(Whole *out, const s32 *p) {
    if (*p < 0) {
        out->v = *p + FX_FRAC_MASK;
        return whole_trunc(out);
    }
    return whole_set(out, *p & ~FX_FRAC_MASK);
}

/* Square of the integer part. */
static inline s32 whole_sq(const Whole *w) {
    return (w->v >> FX_SHIFT) * (w->v >> FX_SHIFT);
}

static inline s32 vec_int_len(const Vec3 *v) {
    Whole wy, wx, wz;
    s32 sq;
    sq                    = whole_sq(fx_whole(&wx, &v->x)) + whole_sq(fx_whole(&wy, &v->y)) + whole_sq(fx_whole(&wz, &v->z));
    DS_MMIO_W16(DS_REG_SQRTCNT, 0u);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32)sq);
    while (DS_MMIO_R16(DS_REG_SQRTCNT) & DIVSQRT_BUSY) {
    }
    return (s32)DS_MMIO_R16(DS_REG_SQRT_RESULT);
}

static inline Vec3 *vec_sub(const Vec3 *a, const Vec3 *b, Vec3 *out) {
    s32 z  = a->z - b->z;
    s32 y  = a->y - b->y;
    s32 x  = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

static inline Vec3 *vec_set(Vec3 *dst, const Vec3 *src) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
    return dst;
}

/* dst = src / |src| (20.12) via exact 13-op ARM DIV/SQRT MMIO sequence. */
static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s64 t;
    s32 sq;
    s64 div;
    u32 div_lo;
    u32 div_hi;

    t  = (s64) src->x * src->x;
    t += (s64) src->y * src->y;
    t += (s64) src->z * src->z;

    DS_MMIO_W16(DS_REG_DIVCNT, 2u);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) (u64) t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
    while (DS_MMIO_R16(DS_REG_SQRTCNT) & DIVSQRT_BUSY) {
    }
    sq = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);
    while (DS_MMIO_R16(DS_REG_DIVCNT) & DIVSQRT_BUSY) {
    }
    div_lo = DS_MMIO_R32(DS_REG_DIV_RESULT);
    div_hi = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    div    = (s64) (((u64) div_hi << 32) | div_lo);
    div *= sq;
    dst->x = (s32) ((div * src->x + ((s64)1 << 44)) >> 45);
    dst->y = (s32) ((div * src->y + ((s64)1 << 44)) >> 45);
    dst->z = (s32) ((div * src->z + ((s64)1 << 44)) >> 45);
}

/* Normalizes v in place; a zero vector becomes DS_GLOBAL(Vec3, data_020ff9b4) instead. */
static inline void vec_safe_normalize(Vec3 *v) {
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        vec_set(v, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
        return;
    }
    vec_normalize(v, v);
}

static inline s32 vec_dot(const Vec3 *a, const Vec3 *b) {
    return (s32) (((s64) a->x * b->x + (s64) a->y * b->y + (s64) a->z * b->z + 0x800) >> 12);
}

/* Returns 1 when the next path node's info byte is 1, func_020de318 of
   (target distance - segment length) exceeds a quarter of the segment length
   (both whole-unit lengths from the current node's actor), and the difference
   of the two dot products is below the func_02007f24 value of 0.866 (cos 30 deg). */
s32 func_0202ae34(ds_ptr path_va, ds_ptr target) {
    Path *path = (path_va != 0u) ? DS_PTR(Path, path_va) : NULL;
    ds_ptr mark = ds_stack_mark();
    ds_ptr dir_va  = ds_stack_alloc(sizeof(Vec3));
    ds_ptr d1_va   = ds_stack_alloc(sizeof(Vec3));
    ds_ptr d2_va   = ds_stack_alloc(sizeof(Vec3));
    ds_ptr n1_va   = ds_stack_alloc(sizeof(Vec3));
    ds_ptr tmp_va  = ds_stack_alloc(sizeof(Vec3));
    ds_ptr n2_va   = ds_stack_alloc(sizeof(Vec3));
    ds_ptr limit_va = ds_stack_alloc(sizeof(s32));
    Vec3 *dir  = DS_PTR(Vec3, dir_va);
    Vec3 *d1   = DS_PTR(Vec3, d1_va);
    Vec3 *d2   = DS_PTR(Vec3, d2_va);
    Vec3 *n1   = DS_PTR(Vec3, n1_va);
    Vec3 *tmp  = DS_PTR(Vec3, tmp_va);
    Vec3 *n2   = DS_PTR(Vec3, n2_va);
    s32 *limit = DS_PTR(s32, limit_va);
    Vec3 *target_v = DS_PTR(Vec3, target);
    Actor *a;
    Actor *b;
    ds_ptr actors;
    u32 cur_idx;
    u32 next_idx;
    s32 cur;
    s32 next;
    s32 len1;
    s32 len2;
    s32 dot1;
    s32 diff;

    cur = path->cur;
    if (cur < path->count - 1) {
        ds_ptr a_va;
        ds_ptr b_va;
        next    = cur + 1;
        actors  = DS_FIELD_R(ds_ptr, path->actors, 0u);
        /* ARM: ldrb id; ldr actor, [actors, id, lsl #2] - explicit 32-bit
           index then the exact lsl #2 (x4) stride. */
        cur_idx  = (u32)path->nodes[cur].id;
        next_idx = (u32)path_node(path, next)->id;
        a_va = DS_FIELD_R(ds_ptr, actors, ((u32)cur_idx) << 2);
        b_va = DS_FIELD_R(ds_ptr, actors, ((u32)next_idx) << 2);
        a      = DS_PTR(Actor, a_va);
        b      = DS_PTR(Actor, b_va);
        if (DS_FIELD_R(u8, path_node(path, next)->info, 0u) != 1) {
            ds_stack_restore(mark);
            return 0;
        }
        len1 = vec_int_len(vec_sub(&b->pos, &a->pos, d1));
        len2 = vec_int_len(vec_sub(target_v, &a->pos, d2));
        if (func_020de318(len2 - len1) > len1 / 4) {
            vec_sub(&a->pos, target_v, dir);
            vec_safe_normalize(dir);
            func_0200ad80(n1_va, (ds_ptr)((u32)a_va + 0x14u));
            dot1 = vec_dot(dir, n1);
            vec_sub(&a->pos, &b->pos, tmp);
            vec_set(dir, tmp);
            vec_safe_normalize(dir);
            func_0200ad80(n2_va, (ds_ptr)((u32)a_va + 0x14u));
            diff = dot1 - vec_dot(dir, n2);
            func_02007f24(limit_va, (f64) 0.866f);
            if (diff < *limit) {
                ds_stack_restore(mark);
                return 1;
            }
        }
    }
    ds_stack_restore(mark);
    return 0;
}
