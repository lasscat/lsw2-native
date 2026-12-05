/* Converted from lsw2-cpp (func_020a2c9c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    MATH_BUSY       = 0x8000,
    FX_SHIFT        = 12,
    FX_HALF         = 0x800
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
    u8 pad00[0x28];
    Vec3 pos;
    u8 pad34[0x15];
    u8 f49;
    u8 pad4a[0x1f5];
    u8 f23f;
    u8 f240;
    u8 pad241[0x10b];
    Vec3 target;
    u8 pad358[0x20];
    u8 f378;
    u8 pad379[0x3];
    Fx speed;
    s32 maxSpeed;
    s32 accel;
    s32 snap;
    Fx factor;
} Unk;

/* Move pos (0x28) toward target (0x34c) along the target-to-pos line, Q12 units. */
void func_020a2c9c(ds_ptr p_va) {
    Unk *p = (p_va != 0u) ? DS_PTR(Unk, p_va) : NULL;
    Vec3 d;
    Vec3 dir;
    Vec3 dir2;
    Vec3 next;
    Vec3 next2;
    Fx ratio;
    Fx ratio2;
    Fx len;
    Fx len2;
    s64 xx, yy, zz;
    s64 t;
    u64 tp;
    s64 div;
    s32 dist;
    s32 sqrt;
    s32 d2;
    u32 r;
    u32 lo, hi;
    Vec3 *src;

    if (p->f378 == 0) {
        return;
    }
    if (p->f23f != 0 || p->f240 != 0) {
        return;
    }
    d.z  = p->pos.z - p->target.z;
    d.y  = p->pos.y - p->target.y;
    d.x  = p->pos.x - p->target.x;
    xx   = (s64) d.x * d.x;
    yy   = (s64) d.y * d.y;
    zz   = (s64) d.z * d.z;

    /* dist = mag_sq3(xx, yy, zz): SQRTCNT, SQRT_PARAM, busy, SQRT_RESULT. */
    t  = xx + yy + zz;
    tp = (u64) t << 2;
    DS_MMIO_W16(DS_REG_SQRTCNT, (u16) SQRT_MODE_64);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) tp);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (tp >> 32));
    while (DS_MMIO_R16(DS_REG_SQRTCNT) & (u16) MATH_BUSY) {
    }
    r    = DS_MMIO_R32(DS_REG_SQRT_RESULT);
    dist = (s32) (r + 1u) >> 1;

    if (p->speed.v < dist) {
        if (p->speed.v == 0) {
            if (dist <= p->snap) {
                p->speed.v = dist;
            } else {
                p->speed.v += p->accel;
            }
        } else {
            p->speed.v = (s32) (((s64) p->speed.v * p->factor.v + FX_HALF) >> FX_SHIFT);
        }
        if (p->speed.v > p->maxSpeed) {
            p->speed.v = p->maxSpeed;
        }
        if (dist > p->speed.v) {
            dir.x = d.x;
            dir.y = d.y;
            dir.z = d.z;
            if (d.x == 0 && d.y == 0 && d.z == 0) {
                src   = DS_PTR(Vec3, DS_ADDR(data_020ff9b4));
                dir.x = src->x;
                dir.y = src->y;
                dir.z = src->z;
            } else {
                /* vec_normalize(&dir, &dir). */
                t  = (s64) dir.x * dir.x + (s64) dir.y * dir.y + (s64) dir.z * dir.z;
                tp = (u64) t << 2;
                DS_MMIO_W16(DS_REG_DIVCNT, (u16) DIV_MODE_64_64);
                DS_MMIO_W32(DS_REG_DIV_NUMER, (u32) ((u64) 1 << 56));
                DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, (u32) (((u64) 1 << 56) >> 32));
                DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) (u64) t);
                DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
                DS_MMIO_W16(DS_REG_SQRTCNT, (u16) SQRT_MODE_64);
                DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) tp);
                DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (tp >> 32));
                while (DS_MMIO_R16(DS_REG_SQRTCNT) & (u16) MATH_BUSY) {
                }
                sqrt = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);
                while (DS_MMIO_R16(DS_REG_DIVCNT) & (u16) MATH_BUSY) {
                }
                lo = DS_MMIO_R32(DS_REG_DIV_RESULT);
                hi = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
                div = (s64) (((u64) hi << 32) | (u64) lo);
                div *= sqrt;
                dir.x = (s32) ((div * dir.x + ((s64) 1 << 44)) >> 45);
                dir.y = (s32) ((div * dir.y + ((s64) 1 << 44)) >> 45);
                dir.z = (s32) ((div * dir.z + ((s64) 1 << 44)) >> 45);
            }
            /* vec_scale(&dir, &p->speed). */
            dir.x = (s32) (((s64) dir.x * p->speed.v + FX_HALF) >> FX_SHIFT);
            dir.y = (s32) (((s64) dir.y * p->speed.v + FX_HALF) >> FX_SHIFT);
            dir.z = (s32) (((s64) dir.z * p->speed.v + FX_HALF) >> FX_SHIFT);
            /* vec_add(&next, &p->target, &dir). */
            next.x = p->target.x + dir.x;
            next.y = p->target.y + dir.y;
            next.z = p->target.z + dir.z;
            if (p->pos.x != next.x || p->pos.y != next.y || p->pos.z != next.z) {
                p->pos.x = next.x;
                p->pos.y = next.y;
                p->pos.z = next.z;
                p->f49   = 1;
            }
            /* len = vec_len_p(&len, &dir): SQRTCNT, SQRT_PARAM, busy, SQRT_RESULT. */
            t  = (s64) dir.x * dir.x + (s64) dir.y * dir.y + (s64) dir.z * dir.z;
            tp = (u64) t << 2;
            DS_MMIO_W16(DS_REG_SQRTCNT, (u16) SQRT_MODE_64);
            DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) tp);
            DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (tp >> 32));
            while (DS_MMIO_R16(DS_REG_SQRTCNT) & (u16) MATH_BUSY) {
            }
            r     = DS_MMIO_R32(DS_REG_SQRT_RESULT);
            len.v = (s32) (r + 1u) >> 1;
            /* divisor = mag_sq3(xx, yy, zz). */
            t  = xx + yy + zz;
            tp = (u64) t << 2;
            DS_MMIO_W16(DS_REG_SQRTCNT, (u16) SQRT_MODE_64);
            DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) tp);
            DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (tp >> 32));
            while (DS_MMIO_R16(DS_REG_SQRTCNT) & (u16) MATH_BUSY) {
            }
            r  = DS_MMIO_R32(DS_REG_SQRT_RESULT);
            d2 = (s32) (r + 1u) >> 1;
            ratio.v = FX_Div(len.v, d2);
            func_020a389c(p_va, ratio.v);
        } else {
            p->speed.v = 0;
        }
    } else if (dist < p->maxSpeed && dist != 0) {
        /* p->speed.v = fx_div(p->speed.v, p->factor). */
        p->speed.v = FX_Div(p->speed.v, p->factor.v);
        if (p->speed.v <= p->accel) {
            p->speed.v = 0;
        } else if (p->speed.v >= dist) {
            p->speed.v = 0;
        } else {
            dir2.x = d.x;
            dir2.y = d.y;
            dir2.z = d.z;
            if (d.x == 0 && d.y == 0 && d.z == 0) {
                src    = DS_PTR(Vec3, DS_ADDR(data_020ff9b4));
                dir2.x = src->x;
                dir2.y = src->y;
                dir2.z = src->z;
            } else {
                /* vec_normalize(&dir2, &dir2). */
                t  = (s64) dir2.x * dir2.x + (s64) dir2.y * dir2.y + (s64) dir2.z * dir2.z;
                tp = (u64) t << 2;
                DS_MMIO_W16(DS_REG_DIVCNT, (u16) DIV_MODE_64_64);
                DS_MMIO_W32(DS_REG_DIV_NUMER, (u32) ((u64) 1 << 56));
                DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, (u32) (((u64) 1 << 56) >> 32));
                DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) (u64) t);
                DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
                DS_MMIO_W16(DS_REG_SQRTCNT, (u16) SQRT_MODE_64);
                DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) tp);
                DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (tp >> 32));
                while (DS_MMIO_R16(DS_REG_SQRTCNT) & (u16) MATH_BUSY) {
                }
                sqrt = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);
                while (DS_MMIO_R16(DS_REG_DIVCNT) & (u16) MATH_BUSY) {
                }
                lo = DS_MMIO_R32(DS_REG_DIV_RESULT);
                hi = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
                div = (s64) (((u64) hi << 32) | (u64) lo);
                div *= sqrt;
                dir2.x = (s32) ((div * dir2.x + ((s64) 1 << 44)) >> 45);
                dir2.y = (s32) ((div * dir2.y + ((s64) 1 << 44)) >> 45);
                dir2.z = (s32) ((div * dir2.z + ((s64) 1 << 44)) >> 45);
            }
            /* vec_scale(&dir2, &p->speed). */
            dir2.x = (s32) (((s64) dir2.x * p->speed.v + FX_HALF) >> FX_SHIFT);
            dir2.y = (s32) (((s64) dir2.y * p->speed.v + FX_HALF) >> FX_SHIFT);
            dir2.z = (s32) (((s64) dir2.z * p->speed.v + FX_HALF) >> FX_SHIFT);
            /* vec_add(&next2, &p->target, &dir2). */
            next2.x = p->target.x + dir2.x;
            next2.y = p->target.y + dir2.y;
            next2.z = p->target.z + dir2.z;
            if (p->pos.x != next2.x || p->pos.y != next2.y || p->pos.z != next2.z) {
                p->pos.x = next2.x;
                p->pos.y = next2.y;
                p->pos.z = next2.z;
                p->f49   = 1;
            }
            /* len2 = vec_len_p(&len2, &dir2): SQRTCNT, SQRT_PARAM, busy, SQRT_RESULT. */
            t  = (s64) dir2.x * dir2.x + (s64) dir2.y * dir2.y + (s64) dir2.z * dir2.z;
            tp = (u64) t << 2;
            DS_MMIO_W16(DS_REG_SQRTCNT, (u16) SQRT_MODE_64);
            DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) tp);
            DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (tp >> 32));
            while (DS_MMIO_R16(DS_REG_SQRTCNT) & (u16) MATH_BUSY) {
            }
            r     = DS_MMIO_R32(DS_REG_SQRT_RESULT);
            len2.v = (s32) (r + 1u) >> 1;
            /* divisor = mag_sq3(xx, yy, zz). */
            t  = xx + yy + zz;
            tp = (u64) t << 2;
            DS_MMIO_W16(DS_REG_SQRTCNT, (u16) SQRT_MODE_64);
            DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) tp);
            DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (tp >> 32));
            while (DS_MMIO_R16(DS_REG_SQRTCNT) & (u16) MATH_BUSY) {
            }
            r   = DS_MMIO_R32(DS_REG_SQRT_RESULT);
            d2  = (s32) (r + 1u) >> 1;
            ratio2.v = FX_Div(len2.v, d2);
            func_020a389c(p_va, ratio2.v);
        }
    }
    if (dist == 0) {
        p->speed.v = 0;
    }
}
