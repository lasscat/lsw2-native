/* Converted from lsw2-cpp (func_0200a6c4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Collects up to max grid objects whose box passes the three cross-product
 * tests against the segment from -> to, writes their ds_ptr to out and returns
 * the count. Unless flag is set, func_0204f9bc probes the segment and, when its
 * distance is below PROBE_LIMIT, the end point is replaced by the one
 * func_0204f7dc computes. The grid iterator (func_020555c4) visits each cell.
 *
 * An object is tested once per call: its stamp is set to the value of
 * DS_GLOBAL(s32, data_021019d8), which is incremented here. mask selects
 * object type bits. */
enum {
    PROBE_LIMIT  = 0x2000,
    FILTER_MASK  = 0x200803,
    FILTER_VALUE = 1
};

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 v;
} Fx;

typedef struct {
    ds_ptr obj;
    s32 dist;
} Hit;

typedef struct {
    s32 w[4];
} Rot;

typedef struct {
    s32 w[6];
} Box;

typedef struct {
    s32 w[6]; /* grid, row, column, first row, last row, last column */
} Iter;

typedef struct {
    u8 pad0[4];
    Vec3 pos;
    u8 pad10[0x15];
    s8 kind;
    u8 pad26[2];
    Vec3 size;
} Shape;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u16 types;
    u8 pade[0x12];
    ds_ptr shape;
    u8 pad24[4];
    s32 stamp;
} Obj;

typedef struct Link {
    ds_ptr obj;
    ds_ptr next;
} Link;

static inline void vec_make(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_mid(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 x = a->x + b->x;
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    d->x = x >> 1;
    d->y = y >> 1;
    d->z = z >> 1;
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 x = a->x - b->x;
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    d->x = x;
    d->y = y;
    d->z = z;
}

static inline Vec3 *shape_size(Shape *sh) {
    return &sh->size;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

/* |*x| + m; func_0200af6c stores the absolute value through its first arg. */
static inline s32 fx_abs_add(ds_ptr x_va, s32 m) {
    ds_ptr r_va = ds_stack_alloc((u32) sizeof(Fx));
    Fx *r = DS_PTR(Fx, r_va);
    func_0200af6c(r_va, x_va);
    return r->v + m;
}

static inline s32 fx_abs(s32 v) {
    ds_ptr m = ds_stack_mark();
    ds_ptr x_va = ds_stack_alloc((u32) sizeof(s32));
    ds_ptr r_va = ds_stack_alloc((u32) sizeof(Fx));
    s32 *x = DS_PTR(s32, x_va);
    Fx *r = DS_PTR(Fx, r_va);
    s32 res;
    *x = v;
    func_0200af6c(r_va, x_va);
    res = r->v;
    ds_stack_restore(m);
    return res;
}

s32 func_0200a6c4(ds_ptr from, ds_ptr to_va, ds_ptr out_va, u32 max, s32 mask, u8 flag) {
    const Vec3 *to = DS_PTR(const Vec3, to_va);
    ds_ptr *out = DS_PTR(ds_ptr, out_va);
    ds_ptr mark;
    ds_ptr res_va, rot_va, hit_va, dir_va, mid_va, half_va, ext_va;
    ds_ptr box_va, it_va, one_va;
    ds_ptr ax_va, ay_va, az_va;
    Hit *res;
    Vec3 *hit;
    Vec3 *dir;
    Vec3 *mid;
    Vec3 *half;
    Vec3 *ext;
    Fx *one;
    Fx *ax;
    Fx *ay;
    Fx *az;
    s32 dy;
    s32 dz;
    u32 count;
    ds_ptr n_va;
    s32 dx;
    s32 c;
    s32 lim;
    s32 margin;
    ds_ptr o_va;
    ds_ptr s_va;
    Vec3 e;
    Vec3 end;
    Vec3 size;
    Vec3 cyl;

    mark = ds_stack_mark();
    res_va = ds_stack_alloc((u32) sizeof(Hit));
    rot_va = ds_stack_alloc((u32) sizeof(Rot));
    hit_va = ds_stack_alloc((u32) sizeof(Vec3));
    dir_va = ds_stack_alloc((u32) sizeof(Vec3));
    mid_va = ds_stack_alloc((u32) sizeof(Vec3));
    half_va = ds_stack_alloc((u32) sizeof(Vec3));
    ext_va = ds_stack_alloc((u32) sizeof(Vec3));
    box_va = ds_stack_alloc((u32) sizeof(Box));
    it_va = ds_stack_alloc((u32) sizeof(Iter));
    one_va = ds_stack_alloc((u32) sizeof(Fx));
    az_va = ds_stack_alloc((u32) sizeof(Fx));
    ay_va = ds_stack_alloc((u32) sizeof(Fx));
    ax_va = ds_stack_alloc((u32) sizeof(Fx));
    res = DS_PTR(Hit, res_va);
    hit = DS_PTR(Vec3, hit_va);
    dir = DS_PTR(Vec3, dir_va);
    mid = DS_PTR(Vec3, mid_va);
    half = DS_PTR(Vec3, half_va);
    ext = DS_PTR(Vec3, ext_va);
    one = DS_PTR(Fx, one_va);
    ax = DS_PTR(Fx, ax_va);
    ay = DS_PTR(Fx, ay_va);
    az = DS_PTR(Fx, az_va);

    end.x = to->x;
    end.y = to->y;
    end.z = to->z;
    if (!flag) {
        func_0204f9bc(res_va,
            DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x384),
            from, to_va, 0);
        if (res->dist < PROBE_LIMIT) {
            vec_sub(dir, to, DS_PTR(const Vec3, from));
            func_0204c7b0(rot_va, res->obj);
            func_0204f7dc(hit_va, from, dir_va, rot_va, 0);
            vec_set(&end, hit);
        }
    }
    vec_mid(mid, DS_PTR(const Vec3, from), &end);
    vec_sub(half, mid, DS_PTR(const Vec3, from));
    func_0200af6c(az_va, ds_host_to_va(&half->z));
    func_0200af6c(ay_va, ds_host_to_va(&half->y));
    func_0200af6c(ax_va, ds_host_to_va(&half->x));
    vec_make(ext, ax->v, ay->v, az->v);
    func_0204c5fc(box_va, mid_va, ext_va);
    func_02007f24(one_va, 1.0);
    margin = FX_Div(one->v, 0x80000);
    vec_make(&e,
        fx_abs_add(ds_host_to_va(&half->x), margin),
        fx_abs_add(ds_host_to_va(&half->y), margin),
        fx_abs_add(ds_host_to_va(&half->z), margin));
    count = 0;
    vec_make(&size, 0, 0, 0);
    DS_GLOBAL(s32, data_021019d8)++;
    func_020555c4(it_va, (s32) DS_ADDR(data_021094ac), box_va);
    while (!func_02055684(it_va)) {
        n_va = (ds_ptr) func_02055660(it_va);
        while (n_va != 0u) {
            Link *n = DS_PTR(Link, n_va);
            Obj *o;
            s32 stamp;
            o_va = n->obj;
            o = DS_PTR(Obj, o_va);
            if (!(mask & o->types)) {
                n_va = n->next;
                continue;
            }
            if ((o->flags & FILTER_MASK) != FILTER_VALUE) {
                n_va = n->next;
                continue;
            }
            stamp = DS_GLOBAL(s32, data_021019d8);
            if (o->stamp == stamp) {
                n_va = n->next;
                continue;
            }
            o->stamp = stamp;
            s_va = o->shape;
            if (s_va == 0u) {
                n_va = n->next;
                continue;
            }
            {
                Shape *s = DS_PTR(Shape, s_va);
                if (s->kind != 3) {
                    if (s->kind != 5) {
                        n_va = n->next;
                        continue;
                    }
                    vec_set(&size, shape_size(s));
                } else {
                    vec_make(&cyl, s->size.y, s->size.x, s->size.y);
                    vec_set(&size, &cyl);
                }
                dz = mid->z - s->pos.z;
                dy = mid->y - s->pos.y;
                dx = mid->x - s->pos.x;
                lim = fx_mul(size.y, e.z) + fx_mul(size.z, e.y);
                c   = fx_mul(dy, half->z) - fx_mul(dz, half->y);
                if (fx_abs(c) > lim) {
                    n_va = n->next;
                    continue;
                }
                lim = fx_mul(size.z, e.x) + fx_mul(size.x, e.z);
                c   = fx_mul(dz, half->x) - fx_mul(dx, half->z);
                if (fx_abs(c) > lim) {
                    n_va = n->next;
                    continue;
                }
                c   = fx_mul(dx, half->y) - fx_mul(dy, half->x);
                lim = fx_mul(size.x, e.y) + fx_mul(size.y, e.x);
                if (fx_abs(c) > lim) {
                    n_va = n->next;
                    continue;
                }
            }
            out[count] = o_va;
            count++;
            if (count >= max) {
                ds_stack_restore(mark);
                return (s32) count;
            }
            n_va = n->next;
        }
        func_02055630(it_va);
    }
    ds_stack_restore(mark);
    return (s32) count;
}
