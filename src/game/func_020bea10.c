/* Converted from lsw2-cpp (func_020bea10) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

/* NDS ARM9 hardware divider and square-root unit registers. */
enum {
    REG_DIVCNT      = 0x04000280,
    REG_DIV_NUMER   = 0x04000290,
    REG_DIV_DENOM   = 0x04000298,
    REG_DIV_RESULT  = 0x040002a0,
    REG_SQRTCNT     = 0x040002b0,
    REG_SQRT_RESULT = 0x040002b4,
    REG_SQRT_PARAM  = 0x040002b8
};
enum {
    DIV_MODE_64_64 = 2,
    SQRT_MODE_64   = 1,
    CNT_BUSY       = 0x8000
};

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/*
 * Unit vector of *s in fx32 (0x1000 = 1.0) into *d, via the hardware units:
 * 2^56 / |s|^2 times ds_sqrt(4 |s|^2) = 2^57 / |s|, then each component times
 * that >> 45 (rounded). A zero vector yields DS_GLOBAL(Vec3, data_020ff9b4) instead.
 */
static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt;
    s64 div;
    u32 t_lo, t_hi;
    u32 r_lo, r_hi;
    if (s->x == 0 && s->y == 0 && s->z == 0) {
        vec_set(d, &DS_GLOBAL(Vec3, data_020ff9b4));
    } else {
        t = (s64) s->x * s->x;
        t += (s64) s->y * s->y;
        t += (s64) s->z * s->z;

        t_lo = (u32)(u64)t;
        t_hi = (u32)((u64)t >> 32);

        /* strh r3,[DIVCNT]=2; str 0/0x1000000 at DIV_NUMER+0/+4;
         * str t_lo/t_hi at DIV_DENOM+0/+4 (exact ARM order and widths). */
        DS_MMIO_W16(REG_DIVCNT, DIV_MODE_64_64);
        DS_MMIO_W32(REG_DIV_NUMER, 0u);
        DS_MMIO_W32(REG_DIV_NUMER + 4u, 0x01000000u);
        DS_MMIO_W32(REG_DIV_DENOM, t_lo);
        DS_MMIO_W32(REG_DIV_DENOM + 4u, t_hi);

        /* strh r3,[SQRTCNT]=1; str (t<<2) low/high at SQRT_PARAM+0/+4:
         * lo = t_lo<<2, hi = (t_hi<<2)|(t_lo>>30), per lsl/orr r6,r5. */
        DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
        DS_MMIO_W32(REG_SQRT_PARAM, t_lo << 2);
        DS_MMIO_W32(REG_SQRT_PARAM + 4u, (t_hi << 2) | (t_lo >> 30));

        /* ldrh [SQRTCNT] busy poll (0x040002b0), then ldr [SQRT_RESULT] (0x040002b4). */
        while (DS_MMIO_R16(REG_SQRTCNT) & CNT_BUSY) {
        }
        sqrt = (s32)DS_MMIO_R32(REG_SQRT_RESULT);

        /* ldrh [DIVCNT] busy poll (0x04000280), then ldr DIV_RESULT low/high. */
        while (DS_MMIO_R16(REG_DIVCNT) & CNT_BUSY) {
        }
        r_lo = DS_MMIO_R32(REG_DIV_RESULT);
        r_hi = DS_MMIO_R32(REG_DIV_RESULT + 4u);
        div  = (s64)((u64)r_lo | ((u64)r_hi << 32));

        div *= sqrt;

        d->x = (s32) ((div * s->x + (1LL << 44)) >> 45);
        d->y = (s32) ((div * s->y + (1LL << 44)) >> 45);
        d->z = (s32) ((div * s->z + (1LL << 44)) >> 45);
    }
}

/*
 * Reads the vector at arg1+0x54; unless it equals DS_GLOBAL(Vec3, data_020ff9b4), normalises it
 * and scales it by (arg0+0x14 >> 2) as an fx32 multiply (rounded). The result
 * is stored into DS_PTR(Vec3, data_0210e6f4)[arg1+0x4c].
 */
void func_020bea10(ds_ptr arg0, ds_ptr arg1) {
    Vec3 v;
    s32 q[4];
    s32 scale;
    s32 k;
    Vec3 *dst;

    v.x = DS_FIELD_R(Vec3, arg1, 0x54).x;
    v.y = DS_FIELD_R(Vec3, arg1, 0x54).y;
    v.z = DS_FIELD_R(Vec3, arg1, 0x54).z;

    if (vec_ne(&v, &DS_GLOBAL(Vec3, data_020ff9b4))) {
        vec_normalize(&v, &v);
        scale                   = DS_FIELD_R(s32, arg0, 0x14) >> 2;
        /* These four are stack slots (str r2,[sp,#0/4/8/12]); q is host-local. */
        q[3]                    = scale;
        q[0]                    = scale;
        v.x                     = (s32) (((s64) v.x * scale + 0x800) >> 12);
        q[1]                    = scale;
        v.y                     = (s32) (((s64) v.y * scale + 0x800) >> 12);
        q[2]                    = scale;
        v.z                     = (s32) (((s64) v.z * scale + 0x800) >> 12);
    } else {
        vec_set(&v, &DS_GLOBAL(Vec3, data_020ff9b4));
    }

    k   = DS_FIELD_R(s32, arg1, 0x4c);
    dst = &DS_PTR(Vec3, DS_ADDR(data_0210e6f4))[k];
    vec_set(dst, &v);
}
