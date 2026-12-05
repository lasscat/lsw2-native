/* Converted from lsw2-cpp (func_02006e88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    s32 sc;
    Vec3 v;
} Out;

static inline f64 ds_f64_from_bits(u32 lo, u32 hi) {
    union {
        u64 u;
        f64 d;
    } cvt;
    cvt.u = ((u64)hi << 32) | (u64)lo;
    return cvt.d;
}

void func_02006e88(ds_ptr arg0, ds_ptr arg1) {
    ds_ptr sp_mark;
    ds_ptr v_va;
    ds_ptr out_va;
    Vec3 *v;
    Out *out;
    s32 q[4];
    s64 t;
    s32 sqrt_val;
    s64 div_val;
    s32 r;
    s32 dz;
    s32 dx;
    s32 a8;
    s32 b8;
    s32 a0;
    s32 b0;

    if (arg1 == 0u) {
        return;
    }

    sp_mark = ds_stack_mark();
    v_va    = ds_stack_alloc((u32)sizeof(Vec3));
    out_va  = ds_stack_alloc((u32)sizeof(Out));
    v       = DS_PTR(Vec3, v_va);
    out     = DS_PTR(Out, out_va);

    a8   = DS_FIELD_R(s32, arg1, 0xb8u);
    b8   = DS_FIELD_R(s32, arg0, 0xb8u);
    a0   = DS_FIELD_R(s32, arg1, 0xb0u);
    b0   = DS_FIELD_R(s32, arg0, 0xb0u);
    dz   = a8 - b8;
    dx   = a0 - b0;
    v->x = dx;
    v->z = dz;
    v->y = 0;

    r = DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, arg1, 0x20u), 0x30u);
    if (a8 >= b8 + r || a8 <= b8 - r) {
        v->x = 0;
    } else {
        v->z = 0;
    }

    if (v->x == 0 && v->y == 0 && v->z == 0) {
        if (v_va != DS_ADDR(data_020ff9b4)) {
            *v = DS_GLOBAL(Vec3, data_020ff9b4);
        }
    } else {
        t = (s64)v->x * v->x;
        t += (s64)v->y * v->y;
        t += (s64)v->z * v->z;

        DS_MMIO_W16(DS_REG_DIVCNT, 2u);
        DS_MMIO_W64(DS_REG_DIV_NUMER, (u64)(1LL << 56));
        DS_MMIO_W64(DS_REG_DIV_DENOM, (u64)t);

        DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
        DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t << 2);

        while (DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) {
        }
        sqrt_val = (s32)DS_MMIO_R32(DS_REG_SQRT_RESULT);

        while (DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) {
        }
        div_val = (s64)DS_MMIO_R64(DS_REG_DIV_RESULT);

        div_val *= sqrt_val;

        v->x = (s32)((div_val * v->x + (1LL << 44)) >> 45);
        v->y = (s32)((div_val * v->y + (1LL << 44)) >> 45);
        v->z = (s32)((div_val * v->z + (1LL << 44)) >> 45);
    }

    out->v.x = v->x;
    out->v.y = v->y;
    out->v.z = v->z;

    /* ARM: 0x3ff00000_00000000 (1.0) */
    func_02007f24(out_va, ds_f64_from_bits(0x00000000u, 0x3ff00000u));

    q[0]     = out->sc;
    q[1]     = out->sc;
    out->v.x = (s32)(((s64)out->v.x * out->sc + 0x800) >> 12);
    q[2]     = out->sc;
    out->v.y = (s32)(((s64)out->v.y * out->sc + 0x800) >> 12);
    q[3]     = out->sc;
    out->v.z = (s32)(((s64)out->v.z * out->sc + 0x800) >> 12);
    (void)q;

    if (arg1 + 0x60u != out_va + 4u) {
        DS_FIELD_W(Vec3, arg1, 0x60u, out->v);
    }
    DS_FIELD_R(u32, arg1, 8u) &= ~0x200u;
    if (arg0 + 0x60u != out_va + 4u) {
        DS_FIELD_W(Vec3, arg0, 0x60u, out->v);
    }
    DS_FIELD_R(u32, arg0, 8u) &= ~0x200u;

    ds_stack_restore(sp_mark);
}
