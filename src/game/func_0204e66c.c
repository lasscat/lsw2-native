/* Converted from lsw2-cpp (func_0204e66c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Vertical support probe and entity separation pass called by func_0204fa60
 * and func_0204ff60.
 *
 * Inputs:
 *   out        - Big result written in place (out->a = accepted displacement,
 *                out->b/f copied from hit->b/c, out->c = plane index pointer
 *                or entity pointer tagged with bit 31, out->d = plane d or 0,
 *                out->e = contact normal).
 *   obj        - Subject entity; requires flags bit 0x20 to run probes. On
 *                non-0x1000000 entity contact, obj->vel (+0x6c..+0x74) receives
 *                a normalized XZ push scaled by push_scale and obj->f64 is
 *                arithmetically halved.
 *   place      - 6-word min/max box from func_0204c5fc, shifted by hit->a via
 *                func_0204c74c.
 *   model      - Collision geometry queried by func_01ff9188 and unpacked via
 *                func_0204c7b0.
 *   min_ny     - Minimum Q12 plane normal Y required to accept a geometry hit.
 *   probe_dist - Base downward Y probe distance (extended when obj->f64 < 0
 *                and obj->f64 < hit->a.y).
 *   push_scale - Q12 scale factor for XZ separation velocity on non-0x1000000
 *                entity contact.
 *   hit        - Initial Hit block (hit->a displacement, hit->b, hit->c).
 *
 * Uncertainty:
 *   obj->f64 (+0x64) is compared against 0 and hit->a.y to extend probe_dist
 *   and halved on non-0x1000000 entity contact; its broader role is not
 *   established here.
 */

enum {
    DIV_MODE_64_64  = 2u,
    SQRT_MODE_64    = 1u,
    MATH_BUSY       = 0x8000u,
    FX_FRAC_BITS    = 12,
    FX_HALF         = 0x800,
    FX_ONE          = 0x1000,
    RES_DIST_LIMIT  = 0x2000,
    ENTRY_SIZE      = 12u,
    OBJ_FLAG_PROBE  = 0x20u,
    ENT_FLAG_TOP    = 0x1000000u
};

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Big {
    Vec3 a; /* 0x00 */
    s32 b;  /* 0x0c */
    s32 c;  /* 0x10: geometry index ptr, or Ent* | 0x80000000 */
    s32 d;  /* 0x14 */
    Vec3 e; /* 0x18: surface normal */
    s32 f;  /* 0x24 */
} Big;

typedef struct Hit {
    Vec3 a; /* 0x00 */
    s32 b;  /* 0x0c */
    s32 c;  /* 0x10 */
    s32 d;  /* 0x14 */
} Hit;

typedef struct Box {
    s32 v[3][2];
} Box;

typedef struct Plane {
    s32 d;
    Vec3 n;
} Plane;

typedef struct Res {
    ds_ptr idx;
    s32 dist;
} Res;

typedef struct Shape {
    u8 pad0[0x4];
    Vec3 pos; /* 0x04 */
} Shape;

typedef struct Ent {
    u8 pad0[0x8];
    u32 flags;    /* 0x08 */
    u8 padc[0x14];
    ds_ptr shape; /* 0x20 */
    u8 pad24[0x40];
    s32 f64;      /* 0x64 */
    s32 f68;      /* 0x68 */
    Vec3 vel;     /* 0x6c */
} Ent;

typedef struct Table {
    u8 pad0[0x10];
    s32 off; /* 0x10 */
} Table;

typedef struct Model {
    u8 pad0[0x4];
    ds_ptr tab; /* 0x04 */
} Model;

DS_STATIC_ASSERT(sizeof(Box) == 0x18, "Box must be 24 bytes");
DS_STATIC_ASSERT(sizeof(Plane) == 0x10, "Plane must be 16 bytes");
DS_STATIC_ASSERT(sizeof(Res) == 0x08, "Res must be 8 bytes");

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline Vec3 *vec_make(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline s32 vec_is_zero(const Vec3 *v) {
    s32 r  = 0;
    s32 xy = 0;
    if (v->x == 0 && v->y == 0) {
        xy = 1;
    }
    if (xy && v->z == 0) {
        r = 1;
    }
    return r;
}

/* Q12 fixed-point multiply with half-LSB rounding. */
static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + FX_HALF) >> FX_FRAC_BITS);
}

/* Adds (x, y, z) into *v; s32 parameters evaluated right-to-left match the
 * z/y/x multiply schedule and r0/ip register coloring on v->x. */
static inline void vec_add_xyz(Vec3 *v, s32 x, s32 y, s32 z) {
    x    = v->x + x;
    v->x = x;
    y    = v->y + y;
    v->y = y;
    z    = v->z + z;
    v->z = z;
}

static inline s32 deref_s32(const s32 *p) {
    const s32 *q = p;
    s32 v = 0;
    if (q) {
        v = *q;
    }
    return v;
}

/* Normalizes a non-zero Q12 vector using the NDS hardware divider and sqrt. */
static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt_val;
    s64 div_val;

    t = (s64)s->x * s->x + (s64)s->y * s->y;
    t += (s64)s->z * s->z;

    DS_MMIO_W16(DS_REG_DIVCNT, DIV_MODE_64_64);
    DS_MMIO_W64(DS_REG_DIV_NUMER, (u64)(1LL << 56));
    DS_MMIO_W64(DS_REG_DIV_DENOM, (u64)t);

    DS_MMIO_W16(DS_REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t << 2);

    while (DS_MMIO_R16(DS_REG_SQRTCNT) & MATH_BUSY) {
    }
    sqrt_val = (s32)DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while (DS_MMIO_R16(DS_REG_DIVCNT) & MATH_BUSY) {
    }
    div_val = (s64)DS_MMIO_R64(DS_REG_DIV_RESULT);

    div_val *= sqrt_val;

    d->x = (s32)((div_val * s->x + (1LL << 44)) >> 45);
    d->y = (s32)((div_val * s->y + (1LL << 44)) >> 45);
    d->z = (s32)((div_val * s->z + (1LL << 44)) >> 45);
}

static inline void vec_unit_self(Vec3 *v) {
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        vec_set(v, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(v, v);
    }
}

void func_0204e66c(ds_ptr out_va, ds_ptr obj_va, ds_ptr place_va, ds_ptr model_va, s32 min_ny, s32 probe_dist, s32 push_scale, ds_ptr hit_va) {
    Big *out         = DS_PTR(Big, out_va);
    Ent *obj         = DS_PTR(Ent, obj_va);
    const Model *model = DS_PTR(const Model, model_va);
    const Hit *hit   = DS_PTR(const Hit, hit_va);

    ds_ptr sp_mark        = ds_stack_mark();
    ds_ptr box_va         = ds_stack_alloc((u32)sizeof(Box));
    ds_ptr probe_delta_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr pl1_va         = ds_stack_alloc((u32)sizeof(Plane));
    ds_ptr step_delta_va  = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr down_delta_va  = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr pl2_va         = ds_stack_alloc((u32)sizeof(Plane));
    ds_ptr res1_va        = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr res2_va        = ds_stack_alloc((u32)sizeof(Res));
    ds_ptr y1_va          = ds_stack_alloc((u32)sizeof(s32));
    ds_ptr y2_va          = ds_stack_alloc((u32)sizeof(s32));

    Box *box          = DS_PTR(Box, box_va);
    Vec3 *probe_delta = DS_PTR(Vec3, probe_delta_va);
    const Plane *pl1  = DS_PTR(const Plane, pl1_va);
    Vec3 *step_delta  = DS_PTR(Vec3, step_delta_va);
    Vec3 *down_delta  = DS_PTR(Vec3, down_delta_va);
    const Res *res1   = DS_PTR(const Res, res1_va);
    const Res *res2   = DS_PTR(const Res, res2_va);
    const s32 *y1     = DS_PTR(const s32, y1_va);
    const s32 *y2     = DS_PTR(const s32, y2_va);

    Vec3 dir;
    Vec3 up;
    s32 *p;
    ds_ptr ent_va;
    ds_ptr shape_va;
    const Shape *shape;
    s32 best_y;
    s32 hit_flag;
    s32 dy;

    out->a.x = 0;
    out->a.y = 0;
    out->a.z = 0;
    out->b   = 0;
    out->c   = 0;
    out->d   = 0;
    out->e.x = 0;
    out->e.y = 0;
    out->e.z = 0;
    out->f   = 0;

    dy = probe_dist;
    vec_set(&out->a, &hit->a);
    out->b = hit->b;
    out->f = hit->c;

    p = (s32 *)box;
    do {
        *p++ = 0;
    } while (p < (s32 *)(box + 1));

    func_0204c74c(place_va, hit_va, box_va);

    shape_va = obj->shape;
    shape    = DS_PTR(const Shape, shape_va);
    if (obj->f64 < 0 && obj->f64 < hit->a.y) {
        dy = obj->f64;
        dy = dy - hit->a.y;
        dy = probe_dist - dy;
    }
    if ((obj->flags & OBJ_FLAG_PROBE) != OBJ_FLAG_PROBE) {
        ds_stack_restore(sp_mark);
        return;
    }

    /* Downward geometry sweep and entity overlap probe. */
    dy            = -dy;
    down_delta->x = 0;
    down_delta->y = dy;
    down_delta->z = 0;
    func_01ff9188(res1_va, model_va, box_va, down_delta_va);

    probe_delta->x = hit->a.x;
    probe_delta->y = hit->a.y;
    probe_delta->z = hit->a.z;
    probe_delta->y += dy;
    ent_va = func_01ffa188(obj_va, shape_va, probe_delta_va);

    best_y   = 0;
    hit_flag = 0;
    if (res1->dist < RES_DIST_LIMIT) {
        ds_ptr tab_va = model->tab;
        const Table *tab = DS_PTR(const Table, tab_va);
        u16 idx1 = DS_FIELD_R(u16, res1->idx, 0u);
        func_0204c7b0(pl1_va, tab_va + (u32)tab->off + (u32)idx1 * ENTRY_SIZE);
        if (pl1->n.y >= min_ny) {
            ds_ptr tab2_va = model->tab;
            const Table *tab2 = DS_PTR(const Table, tab2_va);
            u16 idx2 = DS_FIELD_R(u16, res1->idx, 0u);
            func_0204c7b0(pl2_va, tab2_va + (u32)tab2->off + (u32)idx2 * ENTRY_SIZE);
            func_0204e5a0(y1_va, box_va, pl2_va);
            best_y = *y1;
            out->c = (s32)res1->idx;
            out->d = pl1->d;
            vec_set(&out->e, &pl1->n);
            hit_flag = 1;
        }
    }

    if (ent_va != 0u) {
        const Ent *ent = DS_PTR(const Ent, ent_va);
        ds_ptr ent_shape_va = ent->shape;
        const Shape *ent_shape = DS_PTR(const Shape, ent_shape_va);
        if (ent->flags & ENT_FLAG_TOP) {
            s32 y;
            func_02007f60(y2_va, shape_va, ent_shape_va);
            y = deref_s32(y2) - hit->a.y;
            y += DS_GLOBAL(s32, data_020fe498);
            if (hit_flag == 0 || y > best_y) {
                out->c = (s32)(ent_va | 0x80000000u);
                out->d = 0;
                best_y = y;
                vec_set(&out->e, vec_make(&up, 0, FX_ONE, 0));
                hit_flag = 1;
            }
        } else if (func_01ff84bc(shape_va, ent_shape_va) == 0) {
            /* Non-overlapping entity: push obj horizontally away and halve f64. */
            {
                s32 z = shape->pos.z - ent_shape->pos.z;
                s32 x = shape->pos.x - ent_shape->pos.x;
                s32 y = 0;
                dir.x = x;
                dir.z = z;
                dir.y = y;
            }
            if (vec_is_zero(&dir)) {
                dir.x = FX_ONE;
            } else {
                vec_unit_self(&dir);
            }
            vec_add_xyz(&obj->vel, fx_mul(dir.x, push_scale), fx_mul(dir.y, push_scale), fx_mul(dir.z, push_scale));
            obj->f64 >>= 1;
        }
    }

    if (hit_flag == 0) {
        ds_stack_restore(sp_mark);
        return;
    }

    /* Validate the candidate vertical adjustment against model geometry. */
    step_delta->x = hit->a.x;
    step_delta->y = hit->a.y;
    step_delta->z = hit->a.z;
    step_delta->y += best_y;
    if (step_delta->x != 0 || step_delta->y != 0 || step_delta->z != 0) {
        func_01ff9188(res2_va, model_va, box_va, step_delta_va);
        if (res2->dist < RES_DIST_LIMIT) {
            ds_stack_restore(sp_mark);
            return;
        }
        vec_set(&out->a, step_delta);
    } else {
        vec_set(&out->a, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
    }
    ds_stack_restore(sp_mark);
}
