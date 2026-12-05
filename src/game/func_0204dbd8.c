/* Converted from lsw2-cpp (func_0204dbd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX_FRAC_BITS = 12
};   /* 20.12 fixed point */
enum {
    FX_HALF = 0x800
};     /* one half, added before the shift to round */

/* Hardware divider and square-root unit registers. */
enum {
    HW_BUSY = 0x8000
};    /* DIVCNT/SQRTCNT busy bit */

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;

/* Contact query result filled by func_01ffa338. */
typedef struct {
    s32 id;
    Vec normal;
    s32 dist;
    s32 f14;
    s32 f18;
} Hit;

typedef struct {
    s32 id;
    Vec normal;
} Plane;

typedef struct {
    Vec pos;
    s32 f0c;
    s32 f10;
    s32 count;
    Plane planes[3];
} Result;

typedef struct {
    u8 pad[0x60];
    Vec f60;
} Body;

static inline void VecCopy(Vec *dst, Vec *src) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static inline s32 VecIsZero(Vec *v) {
    return v->x == 0 && v->y == 0 && v->z == 0;
}

static inline s32 FxMul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX_HALF) >> FX_FRAC_BITS);
}

static inline s32 VecDot(Vec *a, Vec *b) {
    return (s32) (((s64) a->x * b->x + (s64) a->y * b->y + (s64) a->z * b->z + FX_HALF) >> FX_FRAC_BITS);
}

static inline void HitInit(Hit *h) {
    h->id       = 0;
    h->normal.x = 0;
    h->normal.y = 0;
    h->normal.z = 0;
    h->dist     = 0x2000;
    h->f14      = 0;
    h->f18      = 0;
}

static inline void PlaneSet(Plane *p, Hit *h) {
    p->id = h->id;
    VecCopy(&p->normal, &h->normal);
}

static inline void VecAdd(Vec *dst, Vec *a, const Vec *b) {
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static inline void Project(Vec *out, Vec *p, Vec *n) {
    if (VecIsZero(p)) {
        out->x = DS_GLOBAL(Vec, data_020ff9b4).x;
        out->y = DS_GLOBAL(Vec, data_020ff9b4).y;
        out->z = DS_GLOBAL(Vec, data_020ff9b4).z;
    } else {
        s32 k;
        k = DS_FIELD_R(s32, DS_ADDR(data_020fe498), 4) - VecDot(p, n);
        /* out = p + n * k: scale into out, then add p */
        out->z = FxMul(n->z, k);
        out->y = FxMul(n->y, k);
        out->x = FxMul(n->x, k);
        VecAdd(out, p, out);
    }
}

/* dst = src / |src| in 20.12: (1 << 56) / |src|^2 from the divider times sqrt(4 |src|^2) from the root unit. */
static inline void VecNormalizeFx(const Vec *src, Vec *dst) {
    s64 t;
    s64 div;
    s32 sqrt_val;
    u32 div_lo;
    u32 div_hi;

    t = (s64) src->x * src->x;
    t += (s64) src->y * src->y;
    t += (s64) src->z * src->z;

    DS_MMIO_W16(DS_REG_DIVCNT, 2);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
    DS_MMIO_W16(DS_REG_SQRTCNT, 1);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & HW_BUSY) != 0) {
    }
    sqrt_val = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & HW_BUSY) != 0) {
    }
    div_lo = DS_MMIO_R32(DS_REG_DIV_RESULT);
    div_hi = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    div = (s64) ((u64) div_lo | ((u64) div_hi << 32));
    div *= sqrt_val;

    dst->x = (s32) ((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32) ((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32) ((div * src->z + (1LL << 44)) >> 45);
}

static inline void VecNormalize(Vec *v) {
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        VecCopy(v, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
    } else {
        VecNormalizeFx(v, v);
    }
}

/* Slides a motion vector against up to three contact planes found by func_01ffa338. */
void func_0204dbd8(ds_ptr out_va, ds_ptr body_va, ds_ptr arg2, ds_ptr arg3, ds_ptr move_va, ds_ptr arg5) {
    ds_ptr mark;
    ds_ptr hit0_va, move1_va, hit1_va, move2_va, hit2_va, axis_va, move3_va, hit3_va;
    Result *out = (out_va != 0u) ? DS_PTR(Result, out_va) : NULL;
    Body *body = (body_va != 0u) ? DS_PTR(Body, body_va) : NULL;
    Vec *move = (move_va != 0u) ? DS_PTR(Vec, move_va) : NULL;
    Hit *hit0;
    Vec *move1;
    Hit *hit1;
    Vec *move2;
    Hit *hit2;
    Vec *axis;
    Vec *move3;
    Hit *hit3;
    Plane *p;
    s32 d;

    mark = ds_stack_mark();
    hit0_va  = ds_stack_alloc(sizeof(Hit));
    move1_va = ds_stack_alloc(sizeof(Vec));
    hit1_va  = ds_stack_alloc(sizeof(Hit));
    move2_va = ds_stack_alloc(sizeof(Vec));
    hit2_va  = ds_stack_alloc(sizeof(Hit));
    axis_va  = ds_stack_alloc(sizeof(Vec));
    move3_va = ds_stack_alloc(sizeof(Vec));
    hit3_va  = ds_stack_alloc(sizeof(Hit));
    hit0  = DS_PTR(Hit, hit0_va);
    move1 = DS_PTR(Vec, move1_va);
    hit1  = DS_PTR(Hit, hit1_va);
    move2 = DS_PTR(Vec, move2_va);
    hit2  = DS_PTR(Hit, hit2_va);
    axis  = DS_PTR(Vec, axis_va);
    move3 = DS_PTR(Vec, move3_va);
    hit3  = DS_PTR(Hit, hit3_va);

    HitInit(hit0);
    func_01ffa338(body_va, arg2, arg3, move_va, arg5, hit0_va);

    out->pos.x = 0;
    out->pos.y = 0;
    out->pos.z = 0;
    out->f0c   = 0;
    out->f10   = 0;
    out->count = 0;
    p          = out->planes;
    do {
        p->id       = 0;
        p->normal.x = 0;
        p->normal.y = 0;
        p->normal.z = 0;
        p++;
    } while (p < out->planes + 3);
    out->f10 = hit0->f18;
    out->f0c = hit0->f14;

    if (hit0->dist > 0x1000) {
        VecCopy(&out->pos, move);
        out->count = 0;
        out->f10   = 0;
        ds_stack_restore(mark);
        return;
    }

    /* First slide, written out: move1 = move + n0 * (margin - dot(move, n0)). */
    if (VecIsZero(move)) {
        move1->x = DS_GLOBAL(Vec, data_020ff9b4).x;
        move1->y = DS_GLOBAL(Vec, data_020ff9b4).y;
        move1->z = DS_GLOBAL(Vec, data_020ff9b4).z;
    } else {
        int k;
        int x;
        int y;
        int z;
        k = VecDot(move, &hit0->normal);
        k = DS_FIELD_R(s32, DS_ADDR(data_020fe498), 4) - k;
        z = move->z;
        z += FxMul(hit0->normal.z, k);
        y       = FxMul(hit0->normal.y, k);
        x       = FxMul(hit0->normal.x, k);
        y       = move->y + y;
        x       = move->x + x;
        move1->x = x;
        move1->y = y;
        move1->z = z;
    }
    HitInit(hit1);
    func_01ffa338(body_va, arg2, arg3, move1_va, arg5, hit1_va);
    if (hit1->dist > 0x1000) {
        VecCopy(&out->pos, move1);
        out->count = 1;
        PlaneSet(&out->planes[0], hit0);
        ds_stack_restore(mark);
        return;
    }

    if (hit1->normal.x == hit0->normal.x && hit1->normal.y == hit0->normal.y && hit1->normal.z == hit0->normal.z) {
        PlaneSet(&out->planes[0], hit0);
        PlaneSet(&out->planes[1], hit1);
        out->count = 2;
        VecCopy(&out->pos, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
        VecCopy(&body->f60, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
        ds_stack_restore(mark);
        return;
    }

    if (out->f0c == 0) {
        out->f0c = hit1->f14;
    }
    Project(move2, move1, &hit1->normal);

    if (VecDot(move2, &hit0->normal) >= 0) {
        HitInit(hit2);
        func_01ffa338(body_va, arg2, arg3, move2_va, arg5, hit2_va);
        if (hit2->dist <= 0x1000) {
            VecCopy(&out->pos, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
            VecCopy(&body->f60, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
            if (out->f0c == 0) {
                out->f0c = hit2->f14;
            }
            out->count = 3;
            PlaneSet(&out->planes[0], hit0);
            PlaneSet(&out->planes[1], hit1);
            PlaneSet(&out->planes[2], hit2);
            ds_stack_restore(mark);
            return;
        }
        VecCopy(&out->pos, move2);
        out->count = 1;
        PlaneSet(&out->planes[0], hit1);
        ds_stack_restore(mark);
        return;
    }

    func_02039eec(axis_va, (ds_ptr)(hit0_va + (u32)4), (ds_ptr)(hit1_va + (u32)4));
    VecNormalize(axis);
    d       = VecDot(axis, move);
    move3->x = FxMul(axis->x, d);
    move3->y = FxMul(axis->y, d);
    move3->z = FxMul(axis->z, d);
    HitInit(hit3);
    func_01ffa338(body_va, arg2, arg3, move3_va, arg5, hit3_va);
    PlaneSet(&out->planes[0], hit0);
    PlaneSet(&out->planes[1], hit1);
    if (hit3->dist <= 0x1000) {
        VecCopy(&out->pos, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
        VecCopy(&body->f60, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
        if (out->f0c == 0) {
            out->f0c = hit3->f14;
        }
        out->count = 3;
        PlaneSet(&out->planes[2], hit3);
        ds_stack_restore(mark);
        return;
    }
    VecCopy(&out->pos, move3);
    out->count = 2;
    ds_stack_restore(mark);
}
