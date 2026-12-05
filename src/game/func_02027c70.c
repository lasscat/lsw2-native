/* Converted from lsw2-cpp (func_02027c70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} Fx;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} FxVec;

typedef struct {
    u16 v;} H;

typedef struct {
    u16 v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;} Key;

typedef struct {
    u8 pad0[0xc];
    u16 fc;
    u8 pad_e[0xb0 - 0xe];
    Vec3 pos;
    u8 pad_bc[0xca - 0xbc];
    H fca;} Target;

typedef struct {
    ds_ptr vptr;
    s32 p0;
    s32 p1;
    s32 p2;
    s32 f10;
    s32 a0;
    s32 a1;
    s32 a2;
    s32 sum;
    u8 f24[4];
    s32 b0;
    s32 b1;
    s32 b2;} Obj;

/* NDS math unit: SQRTCNT 0x040002B0 (bit 0 = 64-bit input, bit 15 = busy), SQRT_RESULT 0x040002B4. */
enum {
    REG_SQRTCNT_ADDR     = 0x40002B0,
    REG_SQRT_RESULT_ADDR = 0x40002B4,
    REG_SQRT_PARAM_ADDR  = 0x40002B8  /* r3 + 0x08 in the frozen ARM */
};
enum {
    SQRT_MODE_64BIT = 1,
    SQRT_BUSY       = 0x8000
};
/* Binary angles (0x10000 = 360 degrees) and 20.12 fixed-point values. */
enum {
    ANGLE_10_DEG  = 0x71c,
    ANGLE_30_DEG  = 0x1555,
    ANGLE_180_DEG = 0x8000
};
enum {
    FX_15  = 0xf000,
    FX_100 = 0x64000,
    FX_225 = 0xe1000
};

/* Obj field byte offsets (exact 32-bit ARM9 layout). */
enum {
    OBJ_VPTR = 0x00, OBJ_P0 = 0x04, OBJ_P1 = 0x08, OBJ_P2 = 0x0c,
    OBJ_F10 = 0x10, OBJ_A0 = 0x14, OBJ_A1 = 0x18, OBJ_A2 = 0x1c,
    OBJ_SUM = 0x20, OBJ_F24 = 0x24, OBJ_B0 = 0x28, OBJ_B1 = 0x2c,
    OBJ_B2 = 0x30
};

static inline void vec_set(s32 *v, s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline s32 abs_s(s32 x) {
    return x < 0 ? -x : x;
}

static inline u16 yaw(Fx x, Fx z) {
    return func_020985d8(x.v, z.v);
}

static inline s32 fx_div(s32 a, Fx b) {
    return FX_Div(a, b.v);
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

/* |v| in 20.12: hardware sqrt of 4 * |v|^2, halved with rounding.
 * Exact ARM MMIO sequence at 0x040002b0/b8/bc (poll) and 0x040002b4 (result). */
static inline s32 vec_mag(const FxVec *v) {
    s64 d = (s64) v->x.v * v->x.v;
    d += (s64) v->y.v * v->y.v;
    d += (s64) v->z.v * v->z.v;
    /* strh r2,[r3] @ 0x040002b0, 16-bit; str r2,[r3,#8] @ 0x040002b8;
     * str r1,[r3,#12] @ 0x040002bc: the two W32 cover one aligned 64-bit
     * SQRT_PARAM register and equal (u64)(d << 2). */
    DS_MMIO_W16(REG_SQRTCNT_ADDR, SQRT_MODE_64BIT);
    DS_MMIO_W64(REG_SQRT_PARAM_ADDR, (u64) (d << 2));
    /* ldrh r0,[r3] ; tst #0x8000 ; bne: ARM polls SQRTCNT busy bit. */
    while (DS_MMIO_R16(REG_SQRTCNT_ADDR) & SQRT_BUSY) {
    }
    /* ldr r0,[0x040002b4] (32-bit), then (result + 1) >> 1. */
    return ((s32) DS_MMIO_R32(REG_SQRT_RESULT_ADDR) + 1) >> 1;
}

void func_02027c70(ds_ptr out_va, ds_ptr self_va, s32 mask) {
    ds_ptr mark;
    ds_ptr o_va;
    ds_ptr ext_va;
    ds_ptr list_va;
    Key *out = (out_va != 0u) ? DS_PTR(Key, out_va) : NULL;
    Target *self = (self_va != 0u) ? DS_PTR(Target, self_va) : NULL;
    FxVec diff;
    s32 n;
    s32 i;
    s32 cnt;
    s32 sx, sy, sz;
    u16 ang;
    s16 sang;
    s32 dist;
    s32 k;
    s32 s;
    Fx div;
    Fx dz, dy, dx;
    Fx qz;
    Fx qx;
    H a1, a2, a3;
    H head;
    H b1, b2, b3;

    /* ARM reserves 0xb4 bytes of stack: o at sp+0x40, ext at sp+0x28,
     * list at sp+0x74. These are passed to DS functions as 32-bit DS
     * addresses, so allocate them in the DS scratch arena. */
    mark    = ds_stack_mark();
    o_va    = ds_stack_alloc(sizeof(Obj));
    ext_va  = ds_stack_alloc(sizeof(Vec3));
    list_va = ds_stack_alloc(16u * (u32)sizeof(ds_ptr));

    func_0202732c(out_va);
    DS_FIELD_W(s32, ext_va, 0, FX_15);
    DS_FIELD_W(ds_ptr, o_va, OBJ_VPTR, DS_ADDR(data_020fcd18));
    DS_FIELD_W(s32, ext_va, 4, FX_15);
    DS_FIELD_W(s32, ext_va, 8, FX_15);
    DS_FIELD_W(s32, o_va, OBJ_P0, self->pos.x);
    DS_FIELD_W(s32, o_va, OBJ_P1, self->pos.y);
    DS_FIELD_W(s32, o_va, OBJ_P2, self->pos.z);
    DS_FIELD_W(s32, o_va, OBJ_F10, 0);
    DS_FIELD_W(s32, o_va, OBJ_A0, 0);
    DS_FIELD_W(s32, o_va, OBJ_A1, 0);
    DS_FIELD_W(s32, o_va, OBJ_A2, 0);
    DS_FIELD_W(s32, o_va, OBJ_SUM, 0);
    /* add r0, sp, #0x64 (= &o.f24[0]); mov r1, #-1; bl func_0200af88 */
    func_0200af88(o_va + OBJ_F24, -1);
    DS_FIELD_W(u8, o_va, OBJ_F24 + 2, 0);
    DS_FIELD_W(ds_ptr, o_va, OBJ_VPTR, DS_ADDR(data_020fe438));
    DS_FIELD_W(s32, o_va, OBJ_B0, 0);
    DS_FIELD_W(s32, o_va, OBJ_B1, 0);
    DS_FIELD_W(s32, o_va, OBJ_B2, 0);
    DS_FIELD_W(u8, o_va, OBJ_F24 + 1, 5);
    /* add r0, sp, #0x40 (= &o); add r1, sp, #0x28 (= &ext) */
    func_0204c594(o_va, ext_va);
    sx  = 0;
    sy  = 0;
    sz  = 0;
    cnt = 0;
    /* ldr r2, [sp, #0x74] (= list base); bl func_02055474 */
    n = (s32) func_02055474(DS_ADDR(data_021094ac), o_va, list_va, 16);
    for (i = 0; i < n; i++) {
        /* ldr r3, [ip, lr, lsl #2] : explicit stride-4 index scaling. */
        ds_ptr t_va = DS_FIELD_R(ds_ptr, list_va, (u32) i << 2);
        Target *t = (t_va != 0u) ? DS_PTR(Target, t_va) : NULL;
        if ((mask & t->fc) && t != self) {
            sx += t->pos.x;
            sy += t->pos.y;
            sz += t->pos.z;
            cnt++;
        }
    }
    if (cnt <= 0) {
        ds_stack_restore(mark);
        return;
    }
    div.v = cnt << 12;
    dx    = div;
    sx    = fx_div(sx, dx);
    dy    = div;
    sy    = fx_div(sy, dy);
    dz    = div;
    sz    = fx_div(sz, dz);
    vec_set((s32 *) &diff, sx - self->pos.x, sy - self->pos.y, sz - self->pos.z);
    head = self->fca;
    qz   = diff.z;
    qx   = diff.x;
    ang  = (u16)(yaw(qx, qz) - head.v);
    dist = vec_mag(&diff);
    s    = FX_15 - dist;
    if (s < 0) {
        s = 0;
    }
    /* k = 100 * (s / 15.0)^2 (FX_225 is 15.0 squared). */
    k    = FX_Div(FX_100, FX_225);
    k    = fx_mul(fx_mul(s, s), k) >> 12;
    sang = (s16) ang;
    if (sang < 0) {
        a1.v   = ANGLE_10_DEG;
        b1     = a1;
        out->v = b1.v;
    } else {
        a2.v   = -ANGLE_10_DEG;
        b2     = a2;
        out->v = b2.v;
    }
    out->f4 = k;
    /* within 30 degrees of the heading, or more than 150 degrees off it */
    if (abs_s(sang) < ANGLE_30_DEG) {
        out->f2 = 0;
        out->f5 = k;
    } else {
        s32 m = abs_s(sang);
        a3.v  = ANGLE_30_DEG;
        b3    = a3;
        if (m > (s16) (u16) (ANGLE_180_DEG - b3.v)) {
            out->f2 = 1;
            out->f5 = k;
        }
    }
    ds_stack_restore(mark);
}
