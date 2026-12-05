/* Converted from lsw2-cpp (func_0202b4ec) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;
} Fx;

typedef struct {
    s32 x, y, z;
} Vec3;

/* Partial interface: unknown virtuals retain their observed vtable slots. */
typedef struct {
    u8 pad0[0x64];
    Vec3 target;
    u8 pad70[0x23];
    u8 state;
} Self;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline Fx fx_neg(const Fx *a) {
    Fx r;
    r.v = -a->v;
    return r;
}

static inline s32 fx_mulf(s32 a, Fx b) {
    return fx_mul(a, b.v);
}

static inline Fx fx_sqv(Fx a) {
    Fx r;
    r.v = fx_mul(a.v, a.v);
    return r;
}

/* Empty sink matching argument evaluation order of the original Vec3 scale. */
static inline void vec_sink3(s32 z, s32 y, s32 x) {
    DS_UNUSED(z);
    DS_UNUSED(y);
    DS_UNUSED(x);
}

static inline void vec_scale(Vec3 *v, Fx s) {
    vec_sink3(v->z = fx_mulf(v->z, s), v->y = fx_mulf(v->y, s), v->x = fx_mulf(v->x, s));
}

static inline void vec_dir(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s64 t;
    s32 sqrt_val;
    s64 div;
    u64 t4;

    s32 dz = a->z - b->z;
    s32 dy = a->y - b->y;
    s32 dx = a->x - b->x;

    d->x = dx;
    d->y = dy;
    d->z = dz;
    if (dx == 0 && dy == 0 && dz == 0) {
        vec_set(d, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
        return;
    }
    t = (s64) d->x * d->x;
    t += (s64) d->y * d->y;
    t += (s64) d->z * d->z;

    DS_MMIO_W16(DS_REG_DIVCNT, 2u);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32)(u64)t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32)((u64)t >> 32));

    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    t4 = (u64)t << 2;
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32)t4);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32)(t4 >> 32));

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    sqrt_val = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    div = (s64) (((u64) DS_MMIO_R32(DS_REG_DIV_RESULT + 4u) << 32) |
                 (u64) DS_MMIO_R32(DS_REG_DIV_RESULT));

    div *= (s64) sqrt_val;

    d->x = (s32) ((div * d->x + (1LL << 44)) >> 45);
    d->y = (s32) ((div * d->y + (1LL << 44)) >> 45);
    d->z = (s32) ((div * d->z + (1LL << 44)) >> 45);
}

static inline s32 is_locked(ds_ptr e) {
    s32 r = 0;
    if (DS_FIELD_R(u8, e, 0x40u) != 0 && DS_FIELD_R(u8, e, 0x41u) != 0) {
        s32 m = DS_FIELD_R(s32, e, 0x54u);
        if (m != 0) {
            m -= 4;
        }
        if (m != 0) {
            r = 1;
        }
    }
    return r;
}

static inline s32 is_riding(ds_ptr e) {
    ds_ptr rider = DS_FIELD_R(ds_ptr, e, 0x2cu);
    return rider != 0 && DS_FIELD_R(u8, rider, 0x26u) != 0;
}

enum {
    ENTITY_FLAG_200 = 0x200,
    BLEND_4B        = 0x4b
};

/* Three-state follower update for e against the player position. */
void func_0202b4ec(ds_ptr self_va, ds_ptr e) {
    Self *self = DS_PTR(Self, self_va);
    ds_ptr player  = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu);
    ds_ptr ppos_va = player + (u32)0xb0u;
    ds_ptr pos_va  = e + (u32)0xb0u;
    ds_ptr f6a0_va = e + (u32)0x6a0u;
    ds_ptr target_va = self_va + (u32)0x64u;
    Vec3 *ppos = DS_PTR(Vec3, ppos_va);
    Vec3 *pos  = DS_PTR(Vec3, pos_va);

    ds_ptr mark = ds_stack_mark();
    ds_ptr speed_va = ds_stack_alloc((u32)sizeof(s32));
    ds_ptr a12 = ds_stack_alloc((u32)sizeof(u32));
    ds_ptr a4  = ds_stack_alloc((u32)sizeof(u32));
    ds_ptr a2  = ds_stack_alloc((u32)sizeof(u32));
    ds_ptr adist = ds_stack_alloc((u32)sizeof(u32));
    ds_ptr dir1_va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr dir2_va = ds_stack_alloc((u32)sizeof(Vec3));
    Vec3 *dir1 = DS_PTR(Vec3, dir1_va);
    Vec3 *dir2 = DS_PTR(Vec3, dir2_va);

    Fx speed;
    Fx range;
    Fx lim;
    Fx two;
    s32 dist_val;
    s8 level;
    s32 hit;
    s32 near;

    /* ARM site 0x0202b51c: sret pointer in r0, e in r1, 6 in r2 via [vtable + 0x3c]. */
    DS_VCALL(e, 0x3cu, void (*)(ds_ptr, ds_ptr, s32), speed_va, e, 6);
    speed.v = DS_FIELD_R(s32, speed_va, 0u);
    level = func_02093534((s32)DS_ADDR(data_0210930c), (s32)e);
    if (DS_FIELD_R(u8, e, 0x40u) != 0 && !is_locked(e)) {
        if (func_0204fa30(e + (u32)0x40u) != 5) {
            vec_set(DS_PTR(Vec3, f6a0_va), pos);
        }
    }
    func_02007f24(a12, 12.0);
    func_02007f24(a4, 4.0);
    range.v = *DS_PTR(s32, a4) + fx_mul(*DS_PTR(s32, a12), (s32)((u32)(s32)level << 12));
    hit = func_0200f5d0(pos_va, ppos_va, range.v, adist);
    dist_val = *DS_PTR(s32, adist);
    func_02007f24(a2, 2.0);
    two.v = *DS_PTR(s32, a2);
    lim = fx_sqv(two);
    near = (hit != 0 && dist_val < lim.v) ? 1 : 0;

    switch (self->state) {
        case 0:
            DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 1, 1, 0);
            vec_set(&self->target, ppos);
            self->state = 1;
            DS_FIELD_W(u32, e, 0x8u, DS_FIELD_R(u32, e, 0x8u) | (u32) ENTITY_FLAG_200);
            ds_stack_restore(mark);
            return;
        case 1:
            if (near || hit == 0) {
                vec_set(&self->target, ppos);
                vec_dir(dir1, ppos, pos);
                if (near) {
                    vec_scale(dir1, fx_neg(&speed));
                    func_0201812c(e, ppos_va, 1);
                } else {
                    vec_scale(dir1, speed);
                    func_0201812c(e, ppos_va, 0);
                }
                DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 6, 1, 0, 0);
                if (!is_riding(e)) {
                    func_02017ee4(e, dir1_va, BLEND_4B);
                }
                DS_FIELD_W(u32, e, 0x8u, DS_FIELD_R(u32, e, 0x8u) & ~(u32) ENTITY_FLAG_200);
                self->state = 2;
                ds_stack_restore(mark);
                return;
            }
            DS_VCALL(e, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e, 0, 1, 0, 0);
            DS_FIELD_W(u32, e, 0x8u, DS_FIELD_R(u32, e, 0x8u) | (u32) ENTITY_FLAG_200);
            ds_stack_restore(mark);
            return;
        case 2:
            if (hit != 0 || (func_0200aef8(pos_va, target_va, range.v) != 0 && !near)) {
                vec_set(&self->target, ppos);
                self->state = 1;
                DS_FIELD_W(u32, e, 0x8u, DS_FIELD_R(u32, e, 0x8u) | (u32) ENTITY_FLAG_200);
                ds_stack_restore(mark);
                return;
            }
            vec_set(&self->target, ppos);
            vec_dir(dir2, ppos, pos);
            if (near) {
                vec_scale(dir2, fx_neg(&speed));
                func_0201812c(e, ppos_va, 1);
            } else {
                vec_scale(dir2, speed);
                func_0201812c(e, ppos_va, 0);
            }
            if (!is_riding(e)) {
                func_02017ee4(e, dir2_va, BLEND_4B);
            }
            DS_FIELD_W(u32, e, 0x8u, DS_FIELD_R(u32, e, 0x8u) & ~(u32) ENTITY_FLAG_200);
            ds_stack_restore(mark);
            return;
    }
    ds_stack_restore(mark);
}
