/* Converted from lsw2-cpp (func_02063df8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 v;
} Fx;

typedef struct {
    ds_ptr out;
    Vec3 pos;
    Fx rx;
    s32 ry;
    s32 rz;
    u8 mode;
    u8 slot;
} Follower;

/* fixed-point values with 12 fraction bits */
enum {
    FX_FRAC_BITS = 12,
    FX_FRAC_MASK = 0xFFF
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline s64 vec_dot64(const Vec3 *a, const Vec3 *b) {
    s64 t = (s64)a->x * b->x;
    t += (s64)a->y * b->y;
    t += (s64)a->z * b->z;
    return t;
}

static inline void vec_normalize(Vec3 *v) {
    s64 t;
    u64 t2;
    s32 sqrt_val;
    s64 div;
    u64 div_lo;
    u64 div_hi;

    if (v->x == 0 && v->y == 0 && v->z == 0) {
        vec_set(v, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
        return;
    }
    t = vec_dot64(v, v);

    /* NDS hardware divider (0x04000280..) and 64-bit square-root unit (0x040002B0..) */
    DS_MMIO_W16(0x04000280u, 2u);
    DS_MMIO_W32(0x04000290u, 0u);
    DS_MMIO_W32(0x04000294u, 0x01000000u);
    DS_MMIO_W32(0x04000298u, (u32)(u64)t);
    DS_MMIO_W32(0x0400029Cu, (u32)((u64)t >> 32));

    t2 = (u64)t << 2;
    DS_MMIO_W16(0x040002B0u, 1u);
    DS_MMIO_W32(0x040002B8u, (u32)t2);
    DS_MMIO_W32(0x040002BCu, (u32)(t2 >> 32));

    while (DS_MMIO_R16(0x040002B0u) & 0x8000u) {
    }
    sqrt_val = (s32)DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000u) {
    }
    div_lo = (u64)DS_MMIO_R32(0x040002A0u);
    div_hi = (u64)DS_MMIO_R32(0x040002A4u);
    div    = (s64)((div_hi << 32) | div_lo);

    div *= sqrt_val;

    v->x = (s32)((div * v->x + (1LL << 44)) >> 45);
    v->y = (s32)((div * v->y + (1LL << 44)) >> 45);
    v->z = (s32)((div * v->z + (1LL << 44)) >> 45);
}

static inline void vec_add(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z + b->z;
    s32 y  = a->y + b->y;
    s32 x  = a->x + b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline Vec3 *vec_sub(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z - b->z;
    s32 y  = a->y - b->y;
    s32 x  = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
    return out;
}

static inline void vec_sub_xz(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z - b->z;
    s32 x  = a->x - b->x;
    out->x = x;
    out->y = 0;
    out->z = z;
}

static inline void vec_copy(Vec3 *d, const Vec3 *s) {
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void vec_scale(Vec3 *v, const Fx *s) {
    Fx sx;
    Fx sy;
    Fx sz;
    sx   = *s;
    v->x = fx_mul(v->x, sx.v);
    sy   = *s;
    v->y = fx_mul(v->y, sy.v);
    sz   = *s;
    v->z = fx_mul(v->z, sz.v);
}

static inline void clamp(s32 *v, s32 c, s32 r) {
    if (*v < c - r) {
        *v = c - r;
    } else if (*v > c + r) {
        *v = c + r;
    }
}

static inline s32 vec_sq_whole(const Vec3 *v) {
    Fx tz, tx, ty;
    s32 a, b, c;

    if (v->z < 0) {
        tz.v = (s32)((u32)(v->z + FX_FRAC_MASK) & 0xFFFFF000u);
    } else {
        tz.v = (s32)((u32)v->z & 0xFFFFF000u);
    }
    if (v->x < 0) {
        tx.v = (s32)((u32)(v->x + FX_FRAC_MASK) & 0xFFFFF000u);
    } else {
        tx.v = (s32)((u32)v->x & 0xFFFFF000u);
    }
    if (v->y < 0) {
        ty.v = (s32)((u32)(v->y + FX_FRAC_MASK) & 0xFFFFF000u);
    } else {
        ty.v = (s32)((u32)v->y & 0xFFFFF000u);
    }
    c = ty.v >> FX_FRAC_BITS;
    b = tx.v >> FX_FRAC_BITS;
    a = tz.v >> FX_FRAC_BITS;
    return b * b + c * c + a * a;
}

void func_02063df8(ds_ptr obj_va, ds_ptr target) {
    Follower *obj = (obj_va != 0u) ? DS_PTR(Follower, obj_va) : NULL;
    Vec3 cur;
    Vec3 dir0;
    Vec3 res1;
    Vec3 dir1;
    Vec3 res2;
    Vec3 res0;
    Vec3 diff;
    s32 len2;

    if (obj->out == 0u) {
        return;
    }
    vec_copy(&cur, DS_PTR(const Vec3, obj->out));
    switch (obj->mode) {
        case 0:
            if (func_0200aef8(obj_va + 4u, target, obj->rx.v) == 0) {
                vec_sub(&dir0, DS_PTR(const Vec3, target), &obj->pos);
                vec_normalize(&dir0);
                vec_scale(&dir0, &obj->rx);
                vec_add(&res0, &obj->pos, &dir0);
                vec_set(&cur, &res0);
            } else {
                vec_set(&cur, DS_PTR(const Vec3, target));
            }
            break;
        case 1:
            vec_copy(&res1, DS_PTR(const Vec3, target));
            if (func_0201eec4(obj_va + 4u, target, obj->rx.v) == 0) {
                vec_sub_xz(&dir1, DS_PTR(const Vec3, target), &obj->pos);
                vec_normalize(&dir1);
                {
                    s32 m  = fx_mul(dir1.x, obj->rx.v);
                    res1.x = obj->pos.x;
                    res1.x += m;
                }
                {
                    s32 m  = fx_mul(dir1.z, obj->rx.v);
                    res1.z = obj->pos.z;
                    res1.z += m;
                }
            }
            clamp(&res1.y, obj->pos.y, obj->ry);
            vec_set(&cur, &res1);
            break;
        case 2:
            vec_copy(&res2, DS_PTR(const Vec3, target));
            clamp(&res2.x, obj->pos.x, obj->rx.v);
            clamp(&res2.y, obj->pos.y, obj->ry);
            clamp(&res2.z, obj->pos.z, obj->rz);
            vec_set(&cur, &res2);
            break;
    }

    if (obj->slot == 0) {
        vec_set(DS_PTR(Vec3, obj->out), &cur);
        return;
    }
    {
        u32 slot_word_off = (u32)obj->slot * 4u; /* ARM: lsl #2 word stride */
        u32 *slot_score   = DS_PTR(u32, DS_ADDR(data_02104484));
        u8  *slot_tag     = DS_PTR(u8, DS_ADDR(data_02104480));

        len2 = vec_sq_whole(vec_sub(&diff, &cur, DS_PTR(const Vec3, target)));
        if (DS_FIELD_R(u8, DS_ADDR(data_02104428), 0x6cu) == slot_tag[obj->slot] &&
            (u32)len2 >= DS_FIELD_R(u32, DS_ADDR(data_02104484), slot_word_off)) {
            return;
        }
        vec_set(DS_PTR(Vec3, obj->out), &cur);
        slot_score[obj->slot] = (u32)len2;
        slot_tag[obj->slot]   = DS_FIELD_R(u8, DS_ADDR(data_02104428), 0x6cu);
    }
}
