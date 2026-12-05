/* Converted from lsw2-cpp (func_02096bf0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;

typedef struct {
    s32 value;
} Fixed;

/* Polymorphic region object: offset 0 holds the vtable pointer. */
typedef struct {
    u8 pad0[4];
    Vec c;      /* centre point (Q12) at +0x04 */
    s32 r10;    /* X extent (Q12); radius for KIND_CYLINDER */
    s32 r14;    /* Y extent (Q12); radius for KIND_BALL */
    u8 pad18[7];
    u8 f1f;     /* nonzero: keep the result at the centre height */
    u8 pad20[12];
    u8 kind;    /* 0x2c: 1 ball, 2 cylinder, other -> func_02096374 */
} A;

static inline Vec *initVec(Vec *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline void VecCopy(const Vec *src, Vec *dst) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static inline s32 VecNonZeroXY(const Vec *v) {
    s32 r = 1;
    s32 x = v->x;
    if (x == 0 && v->y == 0) {
        r = 0;
    }
    return r;
}

static inline s32 VecNonZero(const Vec *v) {
    s32 r = 1;
    if (!VecNonZeroXY(v) && v->z == 0) {
        r = 0;
    }
    return r;
}

static inline s64 VecDot64(const Vec *a, const Vec *b) {
    s64 t = (s64) a->x * b->x;
    t += (s64) a->y * b->y;
    t += (s64) a->z * b->z;
    return t;
}

static inline void VecNormalize(const Vec *src, Vec *dst) {
    s64 t;
    s32 sqrt;
    s64 div;

    if (src->x == 0 && src->y == 0 && src->z == 0) {
        VecCopy(DS_PTR(const Vec, DS_ADDR(data_020ff9b4)), dst);
        return;
    }
    t = VecDot64(src, src);

    /* Exact ARM DIV/SQRT coprocessor sequence: 16-bit DIVCNT, four 32-bit
     * numerator/denominator words, 16-bit SQRTCNT, two 32-bit SQRT_PARAM
     * words, then the SQRTCNT busy poll. */
    DS_MMIO_W16(DS_REG_DIVCNT, 2);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0);
    DS_MMIO_W32(0x04000294u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) t);
    DS_MMIO_W32(0x0400029cu, (u32) ((u64) t >> 32));
    DS_MMIO_W16(DS_REG_SQRTCNT, 1);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(0x040002bcu, (u32) (((u64) t << 2) >> 32));

    while (DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) {
    }

    /* The ARM reads the result registers through literal-pool based direct
     * loads, not through the DS_MMIO_R* access forms. Use the same direct
     * handler calls so the MMIO access sequence stays ARM-exact. */
    sqrt = (s32) ds_mmio_r32(DS_REG_SQRT_RESULT);
    while (ds_mmio_r16(DS_REG_DIVCNT) & 0x8000u) {
    }
    div = (s64) (((u64) (u32) ds_mmio_r32(DS_REG_DIV_RESULT)) |
                 ((u64) (u32) ds_mmio_r32(0x040002A4u) << 32));

    div *= sqrt;

    dst->x = (s32) ((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32) ((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32) ((div * src->z + (1LL << 44)) >> 45);
}

static inline s32 multiplyFixed(s32 value, const Fixed *scale) {
    return (s32) (((s64) value * scale->value + 0x800) >> 12);
}

static inline s32 fxMulV(const Fixed *a, const Fixed *b) {
    return (s32) (((s64) a->value * b->value + 0x800) >> 12);
}

static inline Fixed *fxSet(ds_ptr f_va, double d) {
    func_02007f24(f_va, d);
    return DS_PTR(Fixed, f_va);
}

static inline void scaleVector(Vec *v, const Fixed *s) {
    Fixed x = *s;
    Fixed y;
    Fixed z;
    v->x = multiplyFixed(v->x, &x);
    y    = *s;
    v->y = multiplyFixed(v->y, &y);
    z    = *s;
    v->z = multiplyFixed(v->z, &z);
}

enum {
    KIND_BALL     = 1,
    KIND_CYLINDER = 2
};
enum {
    DIR_COMPONENT_RANGE = 1000
};

/* Region virtual method at vtable slot 2 (+0x08): pick a random point in region
 * a and write it to p. The point starts at the centre a->c. Kind 1 draws a
 * random 3D direction in [-1000, 1000], retries while all components are zero,
 * normalises it and scales it by a random length. Kind 2 does the same in the
 * XZ plane with radius int(r10), then adds a random Y offset unless f1f is set.
 * Other kinds jitter inside a box (func_02096374). The scaled direction is not
 * added to p on either kind path, matching the frozen ARM.
 */
void func_02096bf0(ds_ptr a_va, ds_ptr p_va) {
    A *a = DS_PTR(A, a_va);
    Vec *p = DS_PTR(Vec, p_va);
    ds_ptr mark;
    Vec dir1;
    Vec dir2;
    Vec tmp1;
    Vec tmp2;
    ds_ptr rx1_va, ry1_va, rz1_va, unit1_va, len1_va, scale1_va;
    ds_ptr rx2_va, ry2_va, rz2_va, unit2_va, len2_va, scale2_va, dy_va;
    Fixed *rx1, *ry1, *rz1, *unit1, *scale1;
    Fixed *rx2, *ry2, *rz2, *unit2, *scale2, *dy;
    s32 r;
    s32 riz, riy, rix, ril;
    s32 riz2, rix2, ril2, ridy;
    const Fixed *pl1;
    const Fixed *pl2;

    mark = ds_stack_mark();

    if (a->kind == KIND_BALL) {
        rx1_va = ds_stack_alloc((u32) sizeof(Fixed));
        ry1_va = ds_stack_alloc((u32) sizeof(Fixed));
        rz1_va = ds_stack_alloc((u32) sizeof(Fixed));
        unit1_va = ds_stack_alloc((u32) sizeof(Fixed));
        len1_va = ds_stack_alloc((u32) sizeof(Fixed));
        scale1_va = ds_stack_alloc((u32) sizeof(Fixed));
        rx1 = DS_PTR(Fixed, rx1_va);
        ry1 = DS_PTR(Fixed, ry1_va);
        rz1 = DS_PTR(Fixed, rz1_va);
        unit1 = DS_PTR(Fixed, unit1_va);
        scale1 = DS_PTR(Fixed, scale1_va);

        VecCopy(&a->c, p);
        initVec(&dir1, 0, 0, 0);
        do {
            riz = func_02062a7c(-DIR_COMPONENT_RANGE, DIR_COMPONENT_RANGE);
            (void) _dflt(riz);
            func_02007f24(rz1_va, (double) riz);
            riy = func_02062a7c(-DIR_COMPONENT_RANGE, DIR_COMPONENT_RANGE);
            (void) _dflt(riy);
            func_02007f24(ry1_va, (double) riy);
            rix = func_02062a7c(-DIR_COMPONENT_RANGE, DIR_COMPONENT_RANGE);
            (void) _dflt(rix);
            func_02007f24(rx1_va, (double) rix);
            VecCopy(initVec(&tmp1, rx1->value, ry1->value, rz1->value), &dir1);
            if (VecNonZero(&dir1)) {
                break;
            }
        } while (1);
        VecNormalize(&dir1, &dir1);
        func_02007f24(unit1_va, 0.01);
        ril = func_02062a7c(1, (a->r14 >> 12) * 100);
        (void) _dflt(ril);
        pl1 = fxSet(len1_va, (double) ril);
        if (pl1) {
            scale1->value = fxMulV(pl1, unit1);
        }
        scaleVector(&dir1, scale1);
        if (a->f1f != 0) {
            p->y = a->c.y;
        }
    } else if (a->kind == KIND_CYLINDER) {
        rx2_va = ds_stack_alloc((u32) sizeof(Fixed));
        ry2_va = ds_stack_alloc((u32) sizeof(Fixed));
        rz2_va = ds_stack_alloc((u32) sizeof(Fixed));
        unit2_va = ds_stack_alloc((u32) sizeof(Fixed));
        len2_va = ds_stack_alloc((u32) sizeof(Fixed));
        scale2_va = ds_stack_alloc((u32) sizeof(Fixed));
        dy_va = ds_stack_alloc((u32) sizeof(Fixed));
        rx2 = DS_PTR(Fixed, rx2_va);
        ry2 = DS_PTR(Fixed, ry2_va);
        rz2 = DS_PTR(Fixed, rz2_va);
        unit2 = DS_PTR(Fixed, unit2_va);
        scale2 = DS_PTR(Fixed, scale2_va);
        dy = DS_PTR(Fixed, dy_va);

        VecCopy(&a->c, p);
        initVec(&dir2, 0, 0, 0);
        do {
            riz2 = func_02062a7c(-DIR_COMPONENT_RANGE, DIR_COMPONENT_RANGE);
            (void) _dflt(riz2);
            func_02007f24(rz2_va, (double) riz2);
            func_02007f24(ry2_va, 0.0);
            rix2 = func_02062a7c(-DIR_COMPONENT_RANGE, DIR_COMPONENT_RANGE);
            (void) _dflt(rix2);
            func_02007f24(rx2_va, (double) rix2);
            VecCopy(initVec(&tmp2, rx2->value, ry2->value, rz2->value), &dir2);
            if (VecNonZero(&dir2)) {
                break;
            }
        } while (1);
        VecNormalize(&dir2, &dir2);
        func_02007f24(unit2_va, 0.01);
        ril2 = func_02062a7c(1, (a->r10 >> 12) * 100);
        (void) _dflt(ril2);
        pl2 = fxSet(len2_va, (double) ril2);
        if (pl2) {
            scale2->value = fxMulV(pl2, unit2);
        }
        scaleVector(&dir2, scale2);
        if (a->f1f != 0) {
            p->y = a->c.y;
            ds_stack_restore(mark);
            return;
        }
        r = a->r14 >> 12;
        ridy = func_02062a7c(-r * 50, r * 50);
        (void) _dflt(ridy);
        (void) _dmul(0.01, (double) ridy);
        func_02007f24(dy_va, 0.01 * (double) ridy);
        p->y += dy->value;
    } else {
        func_02096374(a_va, p_va);
    }
    ds_stack_restore(mark);
}
