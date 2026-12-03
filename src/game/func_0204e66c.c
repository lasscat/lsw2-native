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
    REG_DIVCNT      = 0x04000280,
    REG_DIV_NUMER   = 0x04000290,
    REG_DIV_DENOM   = 0x04000298,
    REG_DIV_RESULT  = 0x040002a0,
    REG_SQRTCNT     = 0x040002b0,
    REG_SQRT_RESULT = 0x040002b4,
    REG_SQRT_PARAM  = 0x040002b8,
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    MATH_BUSY       = 0x8000,
    FX_FRAC_BITS    = 12,
    FX_HALF         = 0x800,
    FX_ONE          = 0x1000,
    RES_DIST_LIMIT  = 0x2000,
    ENTRY_SIZE      = 12,
    OBJ_FLAG_PROBE  = 0x20,
    ENT_FLAG_TOP    = 0x1000000,
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    Vec3 a; /* 0x00 */
    s32 b;  /* 0x0c */
    s32 c;  /* 0x10: geometry index ptr, or Ent* | 0x80000000 */
    s32 d;  /* 0x14 */
    Vec3 e; /* 0x18: surface normal */
    s32 f;  /* 0x24 */} Big;

typedef struct {
    Vec3 a; /* 0x00 */
    s32 b;  /* 0x0c */
    s32 c;  /* 0x10 */
    s32 d;  /* 0x14 */} Hit;

typedef struct {
    s32 v[3][2];} Box;

typedef struct {
    s32 d;
    Vec3 n;} Plane;

typedef struct {
    ds_ptr idx;
    s32 dist;} Res;

typedef struct {
    u8 pad0[0x4];
    Vec3 pos; /* 0x04 */} Shape;

typedef struct {
    u8 pad0[0x8];
    u32 flags;    /* 0x08 */
    u8 padc[0x14];
    ds_ptr shape; /* 0x20 */
    u8 pad24[0x40];
    s32 f64;      /* 0x64 */
    s32 f68;      /* 0x68 */
    Vec3 vel;     /* 0x6c */} Ent;

typedef struct {
    u8 pad0[0x10];
    s32 off; /* 0x10 */} Table;

typedef struct {
    u8 pad0[0x4];
    ds_ptr tab; /* 0x04 */} Model;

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

static inline s32 vec_is_zero(Vec3 *v) {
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
    return (s32) (((s64) a * b + FX_HALF) >> FX_FRAC_BITS);
}

/* Adds (x, y, z) into *v; int parameters evaluated right-to-left match the
 * z/y/x multiply schedule and r0/ip register coloring on v->x. */
static inline void vec_add_xyz(Vec3 *v, int x, int y, int z) {
    x    = v->x + x;
    v->x = x;
    y    = v->y + y;
    v->y = y;
    z    = v->z + z;
    v->z = z;
}

// FAKE: always-true null test keeps &y2 in r1 so add r1,sp,#0xc; ldr r2,[r1,#0] matches
static inline s32 deref_s32(const s32 *p) {
    const s32 *q = p;
    s32 v;
    if (q) {
        v = *q;
    }
    return v;
}

/* Normalizes a non-zero Q12 vector using the NDS hardware divider and sqrt. */
static inline void vec_normalize(Vec3 *d, Vec3 *s) {
    s64 t;
    s32 sqrt;
    s64 div;

    t = (s64) s->x * s->x + (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    (*(vu16 *) REG_DIVCNT)    = DIV_MODE_64_64;
    (*(vu64 *) REG_DIV_NUMER) = 1LL << 56;
    (*(vu64 *) REG_DIV_DENOM) = t;

    (*(vu16 *) REG_SQRTCNT)   = SQRT_MODE_64;
    (*(u64 *) REG_SQRT_PARAM) = t << 2;

    while ((*(vu16 *) REG_SQRTCNT) & MATH_BUSY) {
    }
    sqrt = (s32) (*(vu32 *) REG_SQRT_RESULT);

    while ((*(vu16 *) REG_DIVCNT) & MATH_BUSY) {
    }
    div = (s64) (*(u64 *) REG_DIV_RESULT);

    div *= sqrt;

    d->x = (s32) ((div * s->x + (1LL << 44)) >> 45);
    d->y = (s32) ((div * s->y + (1LL << 44)) >> 45);
    d->z = (s32) ((div * s->z + (1LL << 44)) >> 45);
}

static inline void vec_unit_self(Vec3 *v) {
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        vec_set(v, DS_ADDR(data_020ff9b4));
    } else {
        vec_normalize(v, v);
    }
}

void func_0204e66c(ds_ptr out_va, ds_ptr obj_va, ds_ptr place, ds_ptr model_va, s32 min_ny, s32 probe_dist, s32 push_scale, ds_ptr hit_va) {
    Big *out = (out_va != 0u) ? DS_PTR(Big, out_va) : NULL;
    Ent *obj = (obj_va != 0u) ? DS_PTR(Ent, obj_va) : NULL;
    Model *model = (model_va != 0u) ? DS_PTR(Model, model_va) : NULL;
    Hit *hit = (hit_va != 0u) ? DS_PTR(Hit, hit_va) : NULL;
    Box box;
    Vec3 probe_delta;
    Plane pl1;
    Vec3 dir;
    Vec3 step_delta;
    Vec3 down_delta;
    Plane pl2;
    Vec3 up;
    Res res1;
    Res res2;
    s32 y1;
    s32 y2;
    s32 *p;
    Ent *ent;
    Shape *shape;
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

    p = (s32 *) &box;
    do {
        *p++ = 0;
    } while (p < (s32 *) (&box + 1));

    func_0204c74c(place, hit, &box);

    shape = obj->shape;
    if (obj->f64 < 0 && obj->f64 < hit->a.y) {
        dy = obj->f64;
        dy = dy - hit->a.y;
        dy = probe_dist - dy;
    }
    if ((obj->flags & OBJ_FLAG_PROBE) != OBJ_FLAG_PROBE) {
        return;
    }

    /* Downward geometry sweep and entity overlap probe. */
    dy           = -dy;
    down_delta.x = 0;
    down_delta.y = dy;
    down_delta.z = 0;
    res1         = func_01ff9188(model, &box, &down_delta);

    probe_delta.x = hit->a.x;
    probe_delta.y = hit->a.y;
    probe_delta.z = hit->a.z;
    probe_delta.y += dy;
    ent = func_01ffa188(obj, shape, &probe_delta);

    best_y   = 0;
    hit_flag = 0;
    if (res1.dist < RES_DIST_LIMIT) {
        Table *tab = model->tab;
        func_0204c7b0((s32 *) &pl1, (s32 *) ((u8 *) tab + tab->off + *res1.idx * ENTRY_SIZE));
        if (pl1.n.y >= min_ny) {
            Table *tab2 = model->tab;
            func_0204c7b0((s32 *) &pl2, (s32 *) ((u8 *) tab2 + tab2->off + *res1.idx * ENTRY_SIZE));
            func_0204e5a0(&y1, &box, &pl2);
            best_y = y1;
            out->c = (s32) res1.idx;
            out->d = pl1.d;
            vec_set(&out->e, &pl1.n);
            hit_flag = 1;
        }
    }

    if (ent != NULL) {
        Shape *ent_shape = ent->shape;
        if (ent->flags & ENT_FLAG_TOP) {
            s32 y;
            func_02007f60(&y2, shape, ent_shape);
            y = deref_s32(&y2) - hit->a.y;
            y += DS_GLOBAL(s32, data_020fe498);
            if (hit_flag == 0 || y > best_y) {
                out->c = (s32) ent | 0x80000000;
                out->d = 0;
                best_y = y;
                vec_set(&out->e, vec_make(&up, 0, FX_ONE, 0));
                hit_flag = 1;
            }
        } else if (func_01ff84bc(shape, ent_shape) == 0) {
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
        return;
    }

    /* Validate the candidate vertical adjustment against model geometry. */
    step_delta.x = hit->a.x;
    step_delta.y = hit->a.y;
    step_delta.z = hit->a.z;
    step_delta.y += best_y;
    if (step_delta.x != 0 || step_delta.y != 0 || step_delta.z != 0) {
        res2 = func_01ff9188(model, &box, &step_delta);
        if (res2.dist < RES_DIST_LIMIT) {
            return;
        }
        vec_set(&out->a, &step_delta);
    } else {
        vec_set(&out->a, DS_ADDR(data_020ff9b4));
    }
}
