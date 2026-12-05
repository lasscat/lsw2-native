/* Converted from lsw2-cpp (func_02035274) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;
} Fx;

/* Binary angle (0x10000 = full turn). */
typedef struct {
    u16 v;
} Angle;

typedef struct {
    Fx x;
    Fx y;
    Fx z;
} VecFx;

typedef struct {
    Angle a;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Key;

typedef struct {
    u8 w[2];
} Weights;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u16 fc;
    u8 pade[0xb0 - 0xe];
    VecFx pos;
    u8 padbc[0xca - 0xbc];
    Angle yaw;
    u8 padcc[0xd4 - 0xcc];
    u8 fd4;
} Entity;

typedef struct {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[0x1e - 0x8];
    u8 f1e;
    u8 pad1f[0x54 - 0x1f];
    ds_ptr f54;
    u8 f58;
} Obj;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s32 abs_s(s32 x) {
    return x < 0 ? -x : x;
}

static inline void vec_set(VecFx *v, s32 x, s32 y, s32 z) {
    v->x.v = x;
    v->y.v = y;
    v->z.v = z;
}

static inline u16 ang_val(Angle a) {
    return a.v;
}

static inline u16 ang_diff(u16 a, Angle b) {
    return (u16) (a - b.v);
}

static inline u16 atan_q(const Fx *z, const Fx *x) {
    return (u16) func_020985d8(x->v, z->v);
}

static inline u16 atan_fx(Fx z, Fx x) {
    return atan_q(&z, &x);
}

static inline void step_dir(VecFx *p, u16 a) {
    u32 idx = (u32) a >> 4;
    s16 s = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (idx << 1u) << 1u);
    s16 c = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), ((idx << 1u) + 1u) << 1u);
    s32 x = fx_mul(s, 0xa000);
    s32 z = fx_mul(c, 0xa000);

    x += p->x.v;
    z += p->z.v;
    vec_set(p, x, p->y.v, z);
}

/* Offset p by 10.0 (fx32 0xa000) along yaw + off / yaw - off. */
static inline void step_p(VecFx *p, u16 yaw, Angle off) {
    step_dir(p, (u16) (yaw + off.v));
}

static inline void step_m(VecFx *p, u16 yaw, Angle off) {
    step_dir(p, (u16) (yaw - off.v));
}

void func_02035274(ds_ptr self_va) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr keys_va = ds_stack_alloc((u32) (sizeof(Key) * 2));
    ds_ptr k32_va = ds_stack_alloc((u32) sizeof(Key));
    ds_ptr k2c_va = ds_stack_alloc((u32) sizeof(Key));
    ds_ptr k26_va = ds_stack_alloc((u32) sizeof(Key));
    ds_ptr k20_va = ds_stack_alloc((u32) sizeof(Key));
    ds_ptr w_va = ds_stack_alloc((u32) sizeof(Weights));
    ds_ptr pos_va = ds_stack_alloc((u32) sizeof(VecFx));
    Key *k32 = DS_PTR(Key, k32_va);
    VecFx *pos = DS_PTR(VecFx, pos_va);
    Weights *w = DS_PTR(Weights, w_va);
    VecFx d;
    s32 radius;
    ds_ptr f4;
    ds_ptr f54;
    u16 diff;

    func_02034978(self_va);
    func_020344f0(self_va, 0);
    if ((DS_FIELD_R(u8, self_va, 0x1eu) & 2u) != 0u) {
        func_02030038(self_va);
        ds_stack_restore(mark);
        return;
    }
    radius = 0x32000;
    *w = DS_FIELD_R(Weights, DS_ADDR(data_020ed284), 0u);
    func_0202732c(keys_va);
    func_0202732c(keys_va + (u32) sizeof(Key));
    func_0202732c(k32_va);
    f4 = DS_FIELD_R(ds_ptr, self_va, 0x4u);
    f54 = DS_FIELD_R(ds_ptr, self_va, 0x54u);
    if ((DS_FIELD_R(u32, f54, 0x8u) & 0x802u) != 0u) {
        func_02034bd0(self_va, 1);
        ds_stack_restore(mark);
        return;
    }
    pos->x.v = DS_FIELD_R(s32, f54, 0xb0u);
    pos->y.v = DS_FIELD_R(s32, f54, 0xb4u);
    pos->z.v = DS_FIELD_R(s32, f54, 0xb8u);
    switch (DS_FIELD_R(u8, self_va, 0x58u)) {
        case 0: {
            Angle o;
            o.v = 0x6000u;
            step_p(pos, DS_FIELD_R(u16, f54, 0xcau), o);
        }
        break;
        case 1: {
            Angle o;
            o.v = 0x6000u;
            step_m(pos, DS_FIELD_R(u16, f54, 0xcau), o);
        }
        break;
        case 2: {
            Angle o;
            o.v = 0x4000u;
            step_p(pos, DS_FIELD_R(u16, f54, 0xcau), o);
        }
        break;
        case 3: {
            Angle o;
            o.v = 0x4000u;
            step_m(pos, DS_FIELD_R(u16, f54, 0xcau), o);
        }
        break;
        case 4:
            break;
        default:
            break;
    }
    if (DS_FIELD_R(u16, f54, 0xcu) == 0x2000u) {
        if (func_0200aef8(pos_va, f4 + (u32) 0xb0u, radius) != 0) {
            DS_FIELD_W(u8, f54, 0xd4u, 1u);
        }
    }
    func_02027590(k2c_va, f4, pos_va);
    func_02027348(keys_va, k2c_va);
    func_020278ac(k26_va, f4);
    func_02027348(keys_va + (u32) sizeof(Key), k26_va);
    func_02027388(k20_va, keys_va, w_va, 2u);
    func_02027348(k32_va, k20_va);
    {
        Angle v;
        v.v = (u16) (DS_FIELD_R(u16, f4, 0xcau) + ang_val(k32->a));
        func_02030540(self_va, (u32) k32->f2, v.v);
    }
    d.z.v = DS_FIELD_R(s32, f54, 0xb8u) - DS_FIELD_R(s32, f4, 0xb8u);
    d.y.v = DS_FIELD_R(s32, f54, 0xb4u) - DS_FIELD_R(s32, f4, 0xb4u);
    d.x.v = DS_FIELD_R(s32, f54, 0xb0u) - DS_FIELD_R(s32, f4, 0xb0u);
    {
        Angle ent_yaw;
        ent_yaw.v = DS_FIELD_R(u16, f4, 0xcau);
        diff = ang_diff(atan_fx(d.z, d.x), ent_yaw);
    }
    if (k32->f3 != 0 || abs_s((s16) diff) > 0x6000) {
        func_0202ff38(self_va);
    }
    ds_stack_restore(mark);
}
