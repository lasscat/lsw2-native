/* Converted from lsw2-cpp (func_02032bd4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;

typedef struct {
    s32 v;
} Fx;

typedef struct {
    u8 pad_00[0x26];
    u8 field_26;
} Sub2c;

typedef struct {
    u8 pad_00[9];
    u8 kind;
} Sub5fc;

typedef struct {
    u8 pad_00[8];
    s32 field_8;
} Sub604;

typedef struct {
    u8 pad_000[8];
    u32 flags;
    u8 pad_00c[0x2c - 0xc];
    ds_ptr field_2c;
    u8 pad_030[0x60 - 0x30];
    Vec field_60;
    u8 pad_06c[0xb0 - 0x6c];
    Vec pos;
    u8 pad_0bc[0x5e0 - 0xbc];
    u8 field_5e0[0x5fc - 0x5e0];
    ds_ptr field_5fc;
    u8 pad_600[4];
    ds_ptr field_604;
    u8 pad_608[0x6bb - 0x608];
    u8 field_6bb;
} Obj;

typedef struct {
    u8 pad_00[4];
    ds_ptr obj;
    u8 pad_08[4];
    u8 field_c;
    u8 pad_0d[3];
    Vec pos;
    s32 field_1c;
    Vec vel;
    Fx scale;
    s32 field_30;
    s32 field_34;
    u16 timer;
    u8 pad_3a[2];
    u8 field_3c;
    u8 field_3d;
} Self;

static inline void vec_sub(const Vec *a, const Vec *b, Vec *out) {
    s32 z  = a->z - b->z;
    s32 y  = a->y - b->y;
    s32 x  = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void vec_set(Vec *d, const Vec *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* DS hardware divider / square-root unit control values. */
enum {
    DIV_MODE_64_64 = 2,
    SQRT_MODE_64   = 1,
    HW_BUSY        = 0x8000
};

/* dst = src / |src| (fx 20.12 unit vector): 2^56 / |src|^2 times ds_sqrt(4 |src|^2), rounded >> 45. */
static inline void vec_normalize(const Vec *src, Vec *dst) {
    s64 t;
    s32 sqrt_val;
    s64 div_val;

    t = (s64)src->x * src->x;
    t += (s64)src->y * src->y;
    t += (s64)src->z * src->z;

    DS_MMIO_W16(DS_REG_DIVCNT, DIV_MODE_64_64);
    DS_MMIO_W64(DS_REG_DIV_NUMER, (u64)(1LL << 56));
    DS_MMIO_W64(DS_REG_DIV_DENOM, (u64)t);

    DS_MMIO_W16(DS_REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t << 2);

    while (DS_MMIO_R16(DS_REG_SQRTCNT) & HW_BUSY) {
    }
    sqrt_val = (s32)DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while (DS_MMIO_R16(DS_REG_DIVCNT) & HW_BUSY) {
    }
    div_val = (s64)DS_MMIO_R64(DS_REG_DIV_RESULT);

    div_val *= sqrt_val;

    dst->x = (s32)((div_val * src->x + (1LL << 44)) >> 45);
    dst->y = (s32)((div_val * src->y + (1LL << 44)) >> 45);
    dst->z = (s32)((div_val * src->z + (1LL << 44)) >> 45);
}

/* fx 20.12 multiply, rounded to nearest. */
static inline s32 fx_mul(s32 a, Fx b) {
    return (s32)(((s64)a * b.v + 0x800) >> 12);
}

/* Scales each component of v by *len (one by-value Fx copy per component). */
static inline void vec_scale(Vec *v, const Fx *len) {
    Fx x, y, z;

    x    = *len;
    v->x = fx_mul(v->x, x);
    y    = *len;
    v->y = fx_mul(v->y, y);
    z    = *len;
    v->z = fx_mul(v->z, z);
}

/*
 * When obj->field_6bb == 0x54: vel = unit(self->pos - obj->pos) * scale, with y zeroed while obj flag 0x20
 * is set and DS_GLOBAL(Vec, data_020ff9b4) used for a zero difference. timer is decremented once per call.
 */
void func_02032bd4(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    ds_ptr obj_va = self->obj;
    Obj *obj      = DS_PTR(Obj, obj_va);
    s32 hit;
    s32 special;
    s32 limit;
    s32 cur;
    s32 cur2;
    Fx val;
    s32 below;

    if (obj->field_6bb == 0x54u) {
        Vec d;
        vec_sub(&self->pos, &obj->pos, &d);
        vec_set(&self->vel, &d);
        if ((DS_PTR(Obj, self->obj)->flags & 0x20u) == 0x20u) {
            self->vel.y = 0;
        }
        if (self->vel.x == 0 && self->vel.y == 0 && self->vel.z == 0) {
            if (self_va + 0x20u != DS_ADDR(data_020ff9b4)) {
                vec_set(&self->vel, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
            }
        } else {
            vec_normalize(&self->vel, &self->vel);
        }
        vec_scale(&self->vel, &self->scale);
    }

    func_0201812c(self->obj, self_va + 0x10u, 0);
    {
        ds_ptr o_va = self->obj;
        Obj *o      = DS_PTR(Obj, o_va);
        s32 busy    = 0;
        if (o->field_2c != 0u && DS_PTR(Sub2c, o->field_2c)->field_26 != 0u) {
            busy = 1;
        }
        if (busy == 0) {
            func_02017ee4(o_va, self_va + 0x20u, 0x4b);
            if (self->vel.y != 0) {
                DS_PTR(Obj, self->obj)->field_60.y = self->vel.y;
            }
        }
    }

    {
        ds_ptr o_va = self->obj;
        Obj *o      = DS_PTR(Obj, o_va);
        s32 res;
        s32 done = 0;
        if ((o->flags & 0x20u) == 0x20u) {
            res = func_0201eec4(o_va + 0xb0u, self_va + 0x10u, self->field_1c);
        } else {
            res = func_0200aef8(o_va + 0xb0u, self_va + 0x10u, self->field_1c);
        }
        if (res != 0) {
            done = 1;
        }
        if (self->timer-- == 0u || done != 0) {
            if (self->field_3c != 0u) {
                ds_ptr p = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
                p        = DS_FIELD_R(ds_ptr, p, 0x38cu);
                p        = DS_FIELD_R(ds_ptr, p, 4u);
                func_020675d8(p + 0x28u, (s32)self->field_3c);
            }
            DS_PTR(Obj, self->obj)->flags |= 0x200u;
            func_02004b68(self->obj, 1u, self->obj, 2);
            self->field_c |= 1u;
            return;
        }
    }

    if (self->field_3d == 0u || DS_PTR(Obj, self->obj)->field_5fc == 0u) {
        return;
    }
    if (func_0202cb44(self->obj + 0x5e0u) == 0) {
        return;
    }

    {
        ds_ptr sp_mark = ds_stack_mark();
        ds_ptr tmp_va  = ds_stack_alloc(4u);
        Obj *cur_obj   = DS_PTR(Obj, self->obj);
        Sub5fc *s      = DS_PTR(Sub5fc, cur_obj->field_5fc);
        special        = 0;
        limit          = DS_PTR(Sub604, cur_obj->field_604)->field_8;
        {
            u32 k = (u32)s->kind - 4u;
            if (k <= 16u && ((1u << k) & 0x18001u) != 0u) {
                special = 1;
            }
        }
        hit = 0;
        func_0202cbd4(tmp_va, cur_obj->field_5fc);
        cur = DS_FIELD_R(s32, tmp_va, 0u);
        if (limit <= cur && special != 0) {
            hit = 1;
        }
        if (hit == 0) {
            s32 res;
            func_0202cbf4(tmp_va, DS_PTR(Obj, self->obj)->field_5fc);
            cur2  = DS_FIELD_R(s32, tmp_va, 0u);
            below = (limit < cur2) ? 1 : 0;
            res   = func_0202c59c(self->obj + 0x5e0u, (s32)(self_va + 0x30u), (s32)(self_va + 0x34u));
            if (below != 0) {
                if (res != 0) {
                    if (special != 0) {
                        hit = 1;
                    }
                } else if (special != 0) {
                    func_0202cbf4(tmp_va, DS_PTR(Obj, self->obj)->field_5fc);
                    val.v = DS_FIELD_R(s32, tmp_va, 0u);
                    if (FX_Div(val.v, 0x2000) - limit > 0) {
                        hit = 1;
                    }
                }
            }
        }
        ds_stack_restore(sp_mark);
    }

    if (hit == 0) {
        return;
    }
    DS_PTR(Obj, self->obj)->flags |= 0x200u;
    self->field_c |= 1u;
    if (self->obj + 0x60u != DS_ADDR(data_020ff9b4)) {
        vec_set(&DS_PTR(Obj, self->obj)->field_60, DS_PTR(Vec, DS_ADDR(data_020ff9b4)));
    }
}
