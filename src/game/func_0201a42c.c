/* Converted from lsw2-cpp (func_0201a42c) for lsw2-native (32-bit NDS Virtual Arena). */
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

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;

typedef struct {
    u8 pad0[0x60];
    Vec v60;
    u8 pad6c[0xb0 - 0x6c];
    Vec pos;
    u8 padbc[0xd1 - 0xbc];
    u8 dirty;
    u8 padd2[0xd4 - 0xd2];
    u8 moving;
    u8 padd5[0xd8 - 0xd5];
    Fixed speed;
    u8 path;
    u8 node;
    u8 mode;
    u8 forward;
} Obj;

static inline void VecSub(const Vec *a, const Vec *b, Vec *out) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void VecAdd(const Vec *a, const Vec *b, Vec *out) {
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline s64 VecDot64(const Vec *a, const Vec *b) {
    s64 t = (s64) a->x * b->x;
    t += (s64) a->y * b->y;
    t += (s64) a->z * b->z;
    return t;
}

static inline void VecCopy(const Vec *src, Vec *dst) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static inline s32 VecNe(const Vec *a, const Vec *b) {
    s32 ne = 0;
    if (!(a->x == b->x && a->y == b->y && a->z == b->z)) {
        ne = 1;
    }
    return ne;
}

static inline s32 multiplyFixed(s32 value, Fixed scale) {
    return (s32) (((s64) value * scale.value + 0x800) >> 12);
}

static inline void scaleVector(Vec *v, const Fixed *s) {
    Fixed x = *s;
    Fixed y = *s;
    Fixed z = *s;
    v->x = multiplyFixed(v->x, x);
    v->y = multiplyFixed(v->y, y);
    v->z = multiplyFixed(v->z, z);
}

/* Exact 13-op ARM MMIO sequence (DIVCNT/DIV_NUMER/DIV_DENOM/SQRTCNT/SQRT_PARAM,
   SQRTCNT busy poll, SQRT_RESULT, DIVCNT busy poll, DIV_RESULT lo/hi). */
static inline void VecNormalize(Vec *v) {
    s64 t;
    s32 sqrt;
    s64 div;
    u32 div_lo;
    u32 div_hi;

    if ((v->x == 0) && (v->y == 0) && (v->z == 0)) {
        VecCopy(DS_PTR(Vec, DS_ADDR(data_020ff9b4)), v);
        return;
    }
    t = VecDot64(v, v);

    DS_MMIO_W16(DS_REG_DIVCNT, 2u);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32) (u64) t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));

    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    sqrt = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    div_lo = DS_MMIO_R32(DS_REG_DIV_RESULT);
    div_hi = DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    div    = (s64) (((u64) div_hi << 32) | div_lo);

    div *= sqrt;

    v->x = (s32) ((div * v->x + ((s64) 1 << 44)) >> 45);
    v->y = (s32) ((div * v->y + ((s64) 1 << 44)) >> 45);
    v->z = (s32) ((div * v->z + ((s64) 1 << 44)) >> 45);
}

enum {
    ARRIVE_RADIUS = 0xa000
};

void func_0201a42c(ds_ptr self, s32 arg1, ...) {
    Obj *o = DS_PTR(Obj, self);
    ds_ptr mark, target_va, dir_va, next_va;
    Vec *target, *dir, *next;
    ds_ptr path_va, pt_va;
    SVec *pt;

    mark = ds_stack_mark();
    target_va = ds_stack_alloc((u32) sizeof(Vec));
    dir_va = ds_stack_alloc((u32) sizeof(Vec));
    next_va = ds_stack_alloc((u32) sizeof(Vec));
    target = DS_PTR(Vec, target_va);
    dir = DS_PTR(Vec, dir_va);
    next = DS_PTR(Vec, next_va);

    path_va = DS_FIELD_R(ds_ptr,
                          DS_FIELD_R(ds_ptr,
                                     DS_FIELD_R(ds_ptr,
                                                DS_FIELD_R(ds_ptr,
                                                           DS_ADDR(data_0210930c),
                                                           0x68),
                                                0x38c),
                                    4),
                          0x34);
    /* ARM: add sl, r2, r0, lsl #3 - the path index is an explicit u32 x8. */
    path_va = (ds_ptr)((u32) path_va + ((u32) o->path) * 8u);
    pt_va = (ds_ptr) func_02067b0c(path_va, (s32) o->node);
    pt = DS_PTR(SVec, pt_va);
    {
        s32 z = (s32) pt->z << 12;
        s32 y = (s32) pt->y << 12;
        s32 x = (s32) pt->x << 12;
        target->x = x;
        target->y = y;
        target->z = z;
    }
    if (o->moving) {
        VecSub(target, &o->pos, dir);
        VecNormalize(dir);
        scaleVector(dir, &o->speed);
        VecAdd(&o->pos, dir, next);
        if (VecNe(&o->pos, next) != 0) {
            VecCopy(next, &o->pos);
            o->dirty = 1;
        }
        o->moving = 0;
    } else {
        VecCopy(DS_PTR(Vec, DS_ADDR(data_020ff9b4)), &o->v60);
    }

    if (func_0200aef8(target_va, (ds_ptr) ((u32) self + 0xb0u), ARRIVE_RADIUS) != 0) {
        switch (o->mode) {
            case 0:
            case 3:
                if (o->forward) {
                    o->node = (u8) (o->node + 1u);
                    if ((u32) o->node >= (u32) func_02067b18(path_va)) {
                        o->node = 0;
                    }
                } else {
                    o->node = (u8) (o->node - 1u);
                    if (o->node == 0) {
                        o->node = (u8) (func_02067b18(path_va) - 1u);
                    }
                }
                break;
            case 1:
            case 4:
                if (o->forward) {
                    if ((u32) o->node < (u32) (func_02067b18(path_va) - 1)) {
                        o->node = (u8) (o->node + 1u);
                    }
                } else if (o->node != 0) {
                    o->node = (u8) (o->node - 1u);
                }
                break;
            case 2:
            case 5:
                if (o->forward) {
                    if ((u32) o->node < (u32) (func_02067b18(path_va) - 1)) {
                        o->node = (u8) (o->node + 1u);
                    } else {
                        o->node = (u8) (o->node - 1u);
                        o->forward = 0;
                    }
                } else if (o->node != 0) {
                    o->node = (u8) (o->node - 1u);
                } else {
                    o->node = (u8) (o->node + 1u);
                    o->forward = 1;
                }
                break;
            default:
                break;
        }
    }
    ds_stack_restore(mark);
    /* ARM: ldr r1, [sp, #92] (@0x5c = arg1); mov r0, r4; bl func_02017bcc. */
    func_02017bcc(self, arg1);
}
