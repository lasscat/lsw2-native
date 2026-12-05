/* Converted from lsw2-cpp (func_020aaad4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Node {
    ds_ptr head;   /* 0x00 */
    Vec3 data;     /* 0x04 */
    Vec3 offset;   /* 0x10 */
    s32 weight;    /* 0x1c */
    s32 max;       /* 0x20 */
    s32 state;     /* 0x24 */
} Node;

typedef struct Link {
    ds_ptr node;   /* 0x00 */
    ds_ptr next;   /* 0x04 */
    ds_ptr prev;   /* 0x08 */
} Link;

typedef struct Owner {
    u8 pad0[0x240];
    u8 instant;    /* 0x240 */
    u8 pad241[0x394 - 0x241];
    u8 list[4];    /* 0x394 */
    ds_ptr head;   /* 0x398 */
    u8 pad39c[0x3cc - 0x39c];
    Vec3 pos;      /* 0x3cc */
} Owner;

enum {
    SQRT_MODE_64BIT = 1,
    SQRT_BUSY       = 0x8000,
    FX_ONE          = 0x1000 /* 1.0 in 20.12 fixed point (FX_Div result) */
};

typedef struct Fx {
    s32 v;
} Fx;

static inline f64 ds_f64_from_bits(u32 lo, u32 hi) {
    union {
        u64 u;
        f64 d;
    } cvt;
    cvt.u = ((u64)hi << 32) | (u64)lo;
    return cvt.d;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline Vec3 *vec_set_xyz(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline s32 fx_mul_p(s32 a, const Fx *b) {
    return (s32)(((s64)a * b->v + 0x800) >> 12);
}

static inline s32 fx_mul(s32 a, Fx b) {
    return fx_mul_p(a, &b);
}

static inline void vec_madd(Vec3 *out, const Vec3 *a, const Vec3 *d, Fx t) {
    vec_set_xyz(out, a->x + fx_mul(d->x, t), a->y + fx_mul(d->y, t), a->z + fx_mul(d->z, t));
}

static inline s64 vec_sqx(const Vec3 *v) {
    return (s64)v->x * v->x;
}

void func_020aaad4(ds_ptr self_va, s32 total) {
    Owner *self = (self_va != 0u) ? DS_PTR(Owner, self_va) : NULL;
    s32 locked  = 0;
    ds_ptr it_va = self->head;
    ds_ptr sp_mark;
    ds_ptr step_va;
    Vec3 p;
    Vec3 zero;
    Vec3 d;

    vec_set(&self->pos, vec_set_xyz(&zero, 0, 0, 0));
    total = 0;
    if (it_va == 0u) {
        return;
    }

    sp_mark = ds_stack_mark();
    step_va = ds_stack_alloc(4u);

    do {
        Link *it    = DS_PTR(Link, it_va);
        ds_ptr n_va = it->node;
        Node *n;
        if (n_va == 0u) {
            goto next;
        }
        n = DS_PTR(Node, n_va);
        if (n->state != 4) {
            if (n->weight < n->max) {
                if (self->instant != 0u) {
                    n->weight = n->max;
                } else {
                    s32 step;
                    /* ARM: 0x3fe99999_a0000000 ((double)0.8f) */
                    func_02007f24(step_va, ds_f64_from_bits(0xa0000000u, 0x3fe99999u));
                    step = DS_FIELD_R(s32, step_va, 0u);
                    n->weight += step;
                    if (n->weight >= n->max) {
                        n->weight = n->max;
                        if (n->state == 5) {
                            func_020aa7c0(self_va, n_va);
                        }
                    }
                }
            }
        } else {
            if (n->weight > 0) {
                s32 step;
                /* ARM: 0x3fe99999_a0000000 ((double)0.8f) */
                func_02007f24(step_va, ds_f64_from_bits(0xa0000000u, 0x3fe99999u));
                step = DS_FIELD_R(s32, step_va, 0u);
                n->weight -= step;
                if (n->weight <= 0) {
                    ds_ptr prev_va = it->prev;
                    func_0205d4c8(self_va + 0x394u, it_va);
                    func_0205e84c((s32)n_va);
                    if (prev_va != 0u) {
                        it_va = DS_PTR(Link, prev_va)->next;
                    } else {
                        it_va = self->head;
                    }
                    continue;
                }
            }
        }
        if (n->state == 3 && n->weight == n->max) {
            locked = 1;
            if (self_va + 0x3ccu != n->head) {
                vec_set(&self->pos, DS_PTR(Vec3, n->head));
            }
        } else if (locked == 0 && n->weight != 0) {
            const Vec3 *h = DS_PTR(Vec3, n->head);
            p.x           = h->x;
            p.y           = h->y;
            p.z           = h->z;
            p.x += n->offset.x;
            p.y += n->offset.y;
            p.z += n->offset.z;
            if (total == 0) {
                vec_set(&self->pos, &p);
            } else {
                Vec3 r;
                Fx t;
                s64 sq;
                d.x = p.x - self->pos.x;
                d.y = p.y - self->pos.y;
                d.z = p.z - self->pos.z;
                sq  = vec_sqx(&d);
                sq += (s64)d.y * d.y;
                sq += (s64)d.z * d.z;
                DS_MMIO_W16(DS_REG_SQRTCNT, SQRT_MODE_64BIT);
                DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)sq << 2);
                while (DS_MMIO_R16(DS_REG_SQRTCNT) & SQRT_BUSY) {
                }
                t.v = FX_ONE - FX_Div(total, total + n->weight);
                vec_madd(&r, &self->pos, &d, t);
                vec_set(&self->pos, &r);
            }
            total += n->weight;
        }
    next:
        it_va = it->next;
    } while (it_va != 0u);

    ds_stack_restore(sp_mark);
}
