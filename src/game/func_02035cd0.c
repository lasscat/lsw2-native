/* Converted from lsw2-cpp (func_02035cd0) for lsw2-native (32-bit NDS Virtual Arena). */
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
    u16 v;
} Ang;

typedef struct {
    u16 v;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
} Key;

typedef struct {
    u8 v[2];
} W2;

typedef struct {
    u8 lo;
    u8 hi;
} W2B;

typedef struct {
    u8 v[3];
} W3;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u8 pad0c[0xb0 - 0xc];
    Vec3 pos;
    u8 padbc[0xca - 0xbc];
    Ang yaw;
    u8 padcc[0xd0 - 0xcc];
    u8 yaw_dirty;
    u8 padd1[0x236 - 0xd1];
    u8 f236;
    u8 pad237;
    ds_ptr f238;
} Ent;

typedef struct {
    u8 pad0[4];
    ds_ptr f4;
    u8 pad8[0x14];
    u8 f1c;
    u8 f1d;
    u8 f1e;
    u8 pad1f[0x44 - 0x1f];
    Ang f44;
    u16 f46;
    ds_ptr f48;
    ds_ptr f4c;
    u8 pad50[4];
    ds_ptr slots[2];
    u8 f5c;
    u8 f5d;
    u8 f5e;
    u8 pad5f;
    ds_ptr f60;
} Obj;

typedef struct {
    u8 pad0[8];
    W2B w2;
    W3 w3;
} WeightTab;

enum {
    REG_DIVCNT      = 0x04000280u,
    REG_DIV_NUMER   = 0x04000290u,
    REG_DIV_DENOM   = 0x04000298u,
    REG_DIV_RESULT  = 0x040002A0u,
    REG_SQRTCNT     = 0x040002B0u,
    REG_SQRT_RESULT = 0x040002B4u,
    REG_SQRT_PARAM  = 0x040002B8u,
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    HW_BUSY         = 0x8000u
};

static inline Ang ang_make(u16 v) {
    Ang a;
    a.v = v;
    return a;
}

static inline u16 ang_get(Ang a) {
    return a.v;
}

static inline u16 ang_val(const Ang *p) {
    return ang_get(*p);
}

static inline Ang ang_add(u16 base, const Ang *d) {
    Ang a;
    a.v = (u16) (base + ang_get(*d));
    return a;
}

static inline s32 fx_mul(s32 a, Fx b) {
    return (s32) (((s64) a * b.v + 0x800) >> 12);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s64 t;
    s32 sqrt_v;
    u32 lo;
    s32 hi;
    s64 div;

    t = (s64) src->x * src->x;
    t += (s64) src->y * src->y;
    t += (s64) src->z * src->z;
    DS_MMIO_W16(REG_DIVCNT, (u16) DIV_MODE_64_64);
    DS_MMIO_W32(REG_DIV_NUMER, 0u);
    DS_MMIO_W32(REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(REG_DIV_DENOM, (u32) (u64) t);
    DS_MMIO_W32(REG_DIV_DENOM + 4u, (u32) ((u64) t >> 32));
    DS_MMIO_W16(REG_SQRTCNT, (u16) SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
    while ((DS_MMIO_R16(REG_SQRTCNT) & HW_BUSY) != 0u) {
    }
    sqrt_v = (s32) DS_MMIO_R32(REG_SQRT_RESULT);
    while ((DS_MMIO_R16(REG_DIVCNT) & HW_BUSY) != 0u) {
    }
    lo  = DS_MMIO_R32(REG_DIV_RESULT);
    hi  = (s32) DS_MMIO_R32(REG_DIV_RESULT + 4u);
    div = (s64) (((u64) (u32) hi << 32) | (u64) lo);
    div *= sqrt_v;
    dst->x = (s32) ((div * src->x + ((s64) 1 << 44)) >> 45);
    dst->y = (s32) ((div * src->y + ((s64) 1 << 44)) >> 45);
    dst->z = (s32) ((div * src->z + ((s64) 1 << 44)) >> 45);
}

static inline void vec_scale(Vec3 *v, const Fx *len) {
    Fx x, y, z;

    x    = *len;
    v->x = fx_mul(v->x, x);
    y    = *len;
    v->y = fx_mul(v->y, y);
    z    = *len;
    v->z = fx_mul(v->z, z);
}

static inline void ent_set_yaw_u(Ent *e, u16 yaw) {
    if (e->yaw.v != yaw) {
        e->yaw.v     = yaw;
        e->yaw_dirty = 1;
    }
}

static inline Ang ang_addm(u16 base, Ang d) {
    return ang_make((u16) (base + d.v));
}

static inline void ang_step_g(u16 *p, u16 step) {
    Ang d;
    const Ang *q = &d;
    d.v          = step;
    *p           = ang_get(ang_addm(*p, *q));
}

static inline Ang ang_add_p(u16 base, const Ang *d) {
    Ang a;
    a.v = (u16) (base + ang_val(d));
    return a;
}

void func_02035cd0(ds_ptr this_va) {
    Obj *obj = DS_PTR(Obj, this_va);
    ds_ptr mark;
    ds_ptr keys2_va, k78_va, tgt_va, push_va, w2_va, w3_va;
    ds_ptr keys3_va, k6e_va, k68_va, k62_va, k5c_va;
    ds_ptr k52_va, k4c_va, k46_va, k40_va;
    Key *keys2;
    Vec3 dir;
    Vec3 *tgt;
    Vec3 *push;
    Fx speed;
    Key *k78;
    W3 *w3;
    Key *k6e;
    Fx range;
    W2 *w2;
    s32 i;

    mark     = ds_stack_mark();
    keys2_va = ds_stack_alloc((u32) (sizeof(Key) * 2u));
    keys2    = DS_PTR(Key, keys2_va);
    k78_va   = ds_stack_alloc((u32) sizeof(Key));
    k78      = DS_PTR(Key, k78_va);
    tgt_va   = ds_stack_alloc((u32) sizeof(Vec3));
    tgt      = DS_PTR(Vec3, tgt_va);
    push_va  = ds_stack_alloc((u32) sizeof(Vec3));
    push     = DS_PTR(Vec3, push_va);
    w2_va    = ds_stack_alloc((u32) sizeof(W2));
    w2       = DS_PTR(W2, w2_va);
    w3_va    = ds_stack_alloc((u32) sizeof(W3));
    w3       = DS_PTR(W3, w3_va);
    keys3_va = ds_stack_alloc((u32) (sizeof(Key) * 3u));
    k6e_va   = ds_stack_alloc((u32) sizeof(Key));
    k6e      = DS_PTR(Key, k6e_va);
    k68_va   = ds_stack_alloc((u32) sizeof(Key));
    k62_va   = ds_stack_alloc((u32) sizeof(Key));
    k5c_va   = ds_stack_alloc((u32) sizeof(Key));
    k52_va   = ds_stack_alloc((u32) sizeof(Key));
    k4c_va   = ds_stack_alloc((u32) sizeof(Key));
    k46_va   = ds_stack_alloc((u32) sizeof(Key));
    k40_va   = ds_stack_alloc((u32) sizeof(Key));

    for (i = 0; i < 2; i++) {
        if (obj->slots[i] != 0u && (DS_PTR(Ent, obj->slots[i])->flags & 0x802u)) {
            obj->slots[i] = 0;
        }
    }
    if (obj->f60 != 0u) {
        Ent *e = DS_PTR(Ent, obj->f60);
        if ((e->flags & 2u) == 2u || obj->f4 != e->f238 || e->f236 == 0) {
            obj->f60 = 0;
        }
    } else if (obj->slots[0] == 0u && obj->slots[1] == 0u) {
        func_02034a90(this_va);
    }

    if (func_020347fc(this_va) != 0) {
        speed.v  = 0x14000;
        w2->v[1] = DS_GLOBAL(WeightTab, data_020ed284).w2.hi;
        w2->v[0] = DS_GLOBAL(WeightTab, data_020ed284).w2.lo;
        func_0202732c(keys2_va);
        func_0202732c(keys2_va + (u32) sizeof(Key));
        func_0202732c(k78_va);
        vec_sub(&dir, &DS_PTR(Ent, obj->f48)->pos, &DS_PTR(Ent, obj->f4)->pos);
        ent_set_yaw_u(DS_PTR(Ent, obj->f4), ang_val(&obj->f44));
        if (func_0200aef8(obj->f48 + 0xb0u, obj->f4 + 0xb0u, speed.v) != 0) {
            keys2[0].f2 = 0;
            keys2[0].f5 = 1;
            keys2[0].f4 = 1;
            {
                Fx z;
                Fx x;
                Ang a;
                z.v        = dir.z;
                x.v        = dir.x;
                a.v        = (u16) ((u16) func_020985d8(x.v, z.v) - ang_val(&DS_PTR(Ent, obj->f4)->yaw));
                keys2[0].v = ang_val(&a);
            }
        } else {
            if (dir.x == 0 && dir.y == 0 && dir.z == 0) {
                vec_set(&dir, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
            } else {
                vec_normalize(&dir, &dir);
            }
            vec_scale(&dir, &speed);
            vec_sub(tgt, &DS_PTR(Ent, obj->f48)->pos, &dir);
            func_02027590(k68_va, obj->f4, tgt_va);
            func_02027348(keys2_va, k68_va);
        }
        func_020278ac(k62_va, obj->f4);
        func_02027348(keys2_va + (u32) sizeof(Key), k62_va);
        func_02027388(k5c_va, keys2_va, w2_va, 2);
        func_02027348(k78_va, k5c_va);
        func_02030540(this_va, k78->f2, ang_get(ang_add(DS_PTR(Ent, obj->f4)->yaw.v, (Ang *) &k78->v)));
        obj->f44.v = ang_val(&DS_PTR(Ent, obj->f4)->yaw);
        func_02018200(obj->f4, obj->f48, 0);
        range.v = (s32) (((s64) speed.v * 0x2000 + 0x800) >> 12);
        if (func_0200aef8(obj->f48 + 0xb0u, obj->f4 + 0xb0u, range.v) == 0) {
            ds_stack_restore(mark);
            return;
        }
        push->x = (s32) (((s64) DS_PTR(s16, DS_ADDR(data_020f88c4))[(obj->f46 >> 4) * 2] * 0x3000 + 0x800) >> 12);
        push->y = 0;
        push->z = (s32) (((s64) DS_PTR(s16, DS_ADDR(data_020f88c4))[(obj->f46 >> 4) * 2 + 1] * 0x3000 + 0x800) >> 12);
        func_02017ee4(obj->f4, push_va, 0x80);
        ang_step_g(&obj->f46, 0x666);
        ds_stack_restore(mark);
        return;
    }

    func_02034978(this_va);
    if (obj->f4c == 0u) {
        func_020344f0(this_va, 0x19);
    }
    if (obj->f1e & 2u) {
        func_02030038(this_va);
        ds_stack_restore(mark);
        return;
    }
    *w3 = DS_GLOBAL(WeightTab, data_020ed284).w3;
    func_0202732c(keys3_va);
    func_0202732c(keys3_va + (u32) sizeof(Key));
    func_0202732c(keys3_va + (u32) (sizeof(Key) * 2u));
    func_0202732c(k6e_va);
    func_0202765c(k52_va, obj->f4, obj->f5c, this_va + 0x5du, obj->f5e, obj->f1c, 1, 0u);
    func_02027348(keys3_va, k52_va);
    func_020278ac(k4c_va, obj->f4);
    func_02027348(keys3_va + (u32) sizeof(Key), k4c_va);
    func_02027c70(k46_va, obj->f4, 2);
    func_02027348(keys3_va + (u32) (sizeof(Key) * 2u), k46_va);
    func_02027388(k40_va, keys3_va, w3_va, 3);
    func_02027348(k6e_va, k40_va);
    func_02030540(this_va, k6e->f2, ang_get(ang_add_p(DS_PTR(Ent, obj->f4)->yaw.v, (Ang *) &k6e->v)));
    if (k6e->f3 != 0) {
        func_0202ff38(this_va);
    }
    ds_stack_restore(mark);
}
