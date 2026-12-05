/* Converted from lsw2-cpp (func_01ff8abc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    MATH_BUSY       = 0x8000,
};

enum {
    FX32_ONE      = 0x1000,    /* Q12 1.0 */
    PROBE_SCALE   = 0x4000,    /* Q12 4.0: the probe offset is 4x the velocity */
    MODE_MASK     = 0x3,       /* actors with both of these mode bits clear are skipped */
    EXCLUDE_FLAGS = 0x2200002, /* actors with any of these flag bits set are skipped */
};

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct Box {
    s32 v[6];} Box;

typedef struct Iter {
    s32 w[6];} Iter;

typedef struct Shape {
    ds_ptr vtable;
    Vec3 pos;
    u8 pad10[0x16];
    u8 enabled;} Shape;

typedef struct Actor {
    ds_ptr vtable;
    u8 pad04[4];
    u32 flags;
    u16 mode;
    u8 pad0e[0x12];
    ds_ptr shape;
    u8 pad24[4];
    s32 stamp;
    u8 pad2c[0x34];
    Vec3 vel;
    Vec3 push;
    u8 pad78[0x647];
    u8 b6bf;} Actor;

typedef struct Link {
    ds_ptr obj;
    ds_ptr next;} Link;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_make(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

/* Q12 unit vector d = s / |s| via the hardware divider and square root:
 * (2^56 / t) * ds_sqrt(4t), scaled down by 2^45, with t = |s|^2. */
static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt;
    s64 div;
    u32 div_lo;
    u32 div_hi;

    t = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    DS_MMIO_W16(DS_REG_DIVCNT, DIV_MODE_64_64);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) (u64) t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));

    DS_MMIO_W16(DS_REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));

    while (DS_MMIO_R16(DS_REG_SQRTCNT) & MATH_BUSY) {
    }
    sqrt = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while (DS_MMIO_R16(DS_REG_DIVCNT) & MATH_BUSY) {
    }
    div_lo = DS_MMIO_R32(DS_REG_DIV_RESULT);
    div_hi = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    div = (s64) (((u64) div_hi << 32) | div_lo);

    div *= sqrt;

    d->x = (s32) ((div * s->x + ((s64) 1 << 44)) >> 45);
    d->y = (s32) ((div * s->y + ((s64) 1 << 44)) >> 45);
    d->z = (s32) ((div * s->z + ((s64) 1 << 44)) >> 45);
}

/* Normalize v in place; a zero vector takes the fallback DS_GLOBAL(Vec3, data_020ff9b4) instead. */
static inline void vec_unit_self(Vec3 *v) {
    if (v->x == 0 && v->y == 0 && v->z == 0) {
        vec_set(v, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(v, v);
    }
}

static inline s32 vec_dot3(const Vec3 *a, s32 x, s32 y, s32 z) {
    s64 t = (s64) a->x * x + (s64) a->y * y + (s64) a->z * z;
    return (s32) ((t + 0x800) >> 12);
}

/* For each actor that self's shape would hit when moved ahead along self's
 * velocity, add a vector to that actor's push field. self's shape is probed at
 * pos + 4 * vel and ends at its original position.
 *
 * Without force, a zero velocity returns at once. force also selects the vector
 * when the two shapes still overlap at rest (see the hit branch). Callers:
 * func_0200dafc passes force = 1, func_02022a3c passes 0.
 */
void func_01ff8abc(ds_ptr self_va, s32 force) {
    Actor *self = DS_PTR(Actor, self_va);
    ds_ptr mark;
    ds_ptr it_va;
    ds_ptr box_va;
    ds_ptr probe_va;
    ds_ptr normal_va;
    Box *box;
    Vec3 *probe;
    Vec3 *normal;
    Vec3 dir;
    ds_ptr shape_va;
    Shape *shape;
    bool allow_b6bf;
    ds_ptr node_va;
    ds_ptr other_va;
    Actor *other;
    ds_ptr other_shape_va;
    Shape *other_shape;

    {
        bool still = self->vel.x == 0 && self->vel.y == 0 && self->vel.z == 0;
        if (still && !force) {
            return;
        }
    }

    mark = ds_stack_mark();
    it_va = ds_stack_alloc(sizeof(Iter));
    box_va = ds_stack_alloc(sizeof(Box));
    probe_va = ds_stack_alloc(sizeof(Vec3));
    normal_va = ds_stack_alloc(sizeof(Vec3));
    box = DS_PTR(Box, box_va);
    probe = DS_PTR(Vec3, probe_va);
    normal = DS_PTR(Vec3, normal_va);

    shape_va = self->shape;
    shape = DS_PTR(Shape, shape_va);
    /* Probe offset: 4x the velocity (Q12), applied to self's shape. */
    {
        s32 z   = fx_mul(self->vel.z, PROBE_SCALE);
        s32 y   = fx_mul(self->vel.y, PROBE_SCALE);
        s32 x   = fx_mul(self->vel.x, PROBE_SCALE);
        probe->x = x;
        probe->y = y;
        probe->z = z;
    }
    shape->pos.x += probe->x;
    shape->pos.y += probe->y;
    shape->pos.z += probe->z;
    /* Bounds of the probed shape: its virtual slot 0x04 fills the zeroed box. */
    {
        s32 *zp = box->v;
        do {
            *zp++ = 0;
        } while (zp < box->v + 6);
    }
    DS_VCALL(shape_va, 0x04u, void (*)(ds_ptr, ds_ptr), shape_va, box_va);
    /* Actors with b6bf set are considered only when self has a MODE_MASK bit and
     * b6bf set. */
    allow_b6bf = false;
    if ((self->mode & MODE_MASK) && self->b6bf != 0) {
        allow_b6bf = true;
    }
    /* New stamp: each actor is handled at most once per call. */
    DS_GLOBAL(s32, data_021019d8)++;
    /* Walk the actor lists of the cells of a 16x16 wrapping grid under box words
     * 0-1 and 4-5 (presumably the X and Z ranges). */
    func_020555c4(it_va, DS_ADDR(data_021094ac), box_va);
    while (!func_02055684(it_va)) {
        for (node_va = func_02055660(it_va); node_va != 0u; node_va = DS_PTR(Link, node_va)->next) {
            Link *node = DS_PTR(Link, node_va);
            other_va = node->obj;
            other = DS_PTR(Actor, other_va);
            if (!(other->mode & MODE_MASK)) {
                continue;
            }
            if (other->flags & EXCLUDE_FLAGS) {
                continue;
            }
            if (other_va == self_va || other->stamp == DS_GLOBAL(s32, data_021019d8)) {
                continue;
            }
            /* func_01ff84a8 tests (1 << the s32 at other+0x84) & 3: that value
             * must be 0 or 1. */
            if (!func_01ff84a8(other_va)) {
                continue;
            }
            if (other->b6bf != 0 && !allow_b6bf) {
                continue;
            }
            other->stamp = DS_GLOBAL(s32, data_021019d8);
            other_shape_va = other->shape;
            if (other_shape_va == 0u) {
                continue;
            }
            other_shape = DS_PTR(Shape, other_shape_va);
            if (other_shape->enabled == 0) {
                continue;
            }
            /* Shape-pair test at the probe position: func_0200aef8 on the
             * positions and the summed sum fields, then a per-kind test. */
            if (!func_01ff84bc(shape_va, other_shape_va)) {
                continue;
            }
            shape->pos.x -= probe->x;
            shape->pos.y -= probe->y;
            shape->pos.z -= probe->z;
            if (force && func_01ff84bc(shape_va, other_shape_va)) {
                /* Still a hit at rest: push other along the X/Z separation from
                 * self, as a Q12 unit vector. Coincident X/Z positions use +Z or
                 * -Z, chosen by comparing the actors' virtual slot 0x08 results
                 * (self lower: +Z). */
                vec_make(&dir, other_shape->pos.x - shape->pos.x, 0, other_shape->pos.z - shape->pos.z);
                if (dir.z == 0 && dir.x == 0) {
                    s32 self_prio = DS_VCALL(self_va, 0x08u, s32 (*)(ds_ptr), self_va);
                    s32 other_prio = DS_VCALL(other_va, 0x08u, s32 (*)(ds_ptr), other_va);
                    if (self_prio < other_prio) {
                        dir.z = FX32_ONE;
                    } else {
                        dir.z = -FX32_ONE;
                    }
                }
                vec_unit_self(&dir);
                other->push.x += dir.x;
                other->push.y += dir.y;
                other->push.z += dir.z;
            } else {
                /* Push other by normal * dot(self->vel, normal) (Q12), with the
                 * normal func_02008c44 returns for the shape pair and the probe
                 * offset (the velocity component along it if it has unit length;
                 * not verified). The constructor/operator temporary of the C++
                 * source is lowered to explicit sequential statements. */
                s32 dot;
                s32 nx;
                s32 ny;
                s32 nz;
                s32 px;
                s32 py;
                s32 pz;
                func_02008c44(normal_va, shape_va, other_shape_va, probe_va);
                nx = normal->x;
                ny = normal->y;
                nz = normal->z;
                dot = vec_dot3(&self->vel, nx, ny, nz);
                px = fx_mul(nx, dot);
                py = fx_mul(ny, dot);
                pz = fx_mul(nz, dot);
                other->push.x += px;
                other->push.y += py;
                other->push.z += pz;
            }
            /* Reapply the probe offset for the next candidate. */
            shape->pos.x += probe->x;
            shape->pos.y += probe->y;
            shape->pos.z += probe->z;
        }
        func_02055630(it_va);
    }
    /* Remove the probe offset. */
    shape->pos.x -= probe->x;
    shape->pos.y -= probe->y;
    shape->pos.z -= probe->z;
    ds_stack_restore(mark);
}
