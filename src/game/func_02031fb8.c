/* Converted from lsw2-cpp (func_02031fb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

#define OBJ_ENT       0x04u
#define OBJ_FLAGS     0x0cu
#define OBJ_STATE     0x0du
#define OBJ_TARGET    0x10u
#define OBJ_RANGE     0x14u
#define OBJ_SPEED     0x18u
#define OBJ_TURN      0x1cu
#define OBJ_TIMER     0x1eu
#define OBJ_ANIM      0x20u

#define ENT_LINK      0x2cu
#define ENT_SUB40     0x40u
#define ENT_POS_X     0xb0u
#define ENT_POS_Y     0xb4u
#define ENT_POS_Z     0xb8u
#define ENT_YAW       0xcau

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u16 v;
} HalfVal;

typedef union {
    s32 v;
} Fx;

typedef struct {
    HalfVal x;
    HalfVal y;
    HalfVal z;
} Rot;

typedef struct {
    s32 a;
    s32 b;
} Pair;

static inline s32 fx_mul_p(s32 a, const Fx *b) {
    return (s32) (((s64) a * b->v + 0x800) >> 12);
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline Vec3 *vec_init(Vec3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

static inline void vec_normalize(Vec3 *d, const Vec3 *s) {
    s64 t;
    s32 sqrt_val;
    s64 div;
    u64 t4;

    t = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    DS_MMIO_W16(DS_REG_DIVCNT, 2u);
    DS_MMIO_W32(DS_REG_DIV_NUMER, 0u);
    DS_MMIO_W32(DS_REG_DIV_NUMER + 4u, 0x01000000u);
    DS_MMIO_W32(DS_REG_DIV_DENOM, (u32)(u64)t);
    DS_MMIO_W32(DS_REG_DIV_DENOM + 4u, (u32)((u64)t >> 32));

    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    t4 = (u64)t << 2;
    DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32)t4);
    DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32)(t4 >> 32));

    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    sqrt_val = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    div = (s64) (((u64) DS_MMIO_R32(DS_REG_DIV_RESULT + 4u) << 32) |
                 (u64) DS_MMIO_R32(DS_REG_DIV_RESULT));

    div *= (s64) sqrt_val;

    d->x = (s32) ((div * s->x + (1LL << 44)) >> 45);
    d->y = (s32) ((div * s->y + (1LL << 44)) >> 45);
    d->z = (s32) ((div * s->z + (1LL << 44)) >> 45);
}

static inline void rot_y(Vec3 *v, u16 a) {
    s32 i = (a >> 4) * 2;
    s32 s = DS_FIELD_R(s16, (ds_ptr)DS_ADDR(data_020f88c4), (u32)(i * 2));
    s32 c = DS_FIELD_R(s16, (ds_ptr)DS_ADDR(data_020f88c4), (u32)((i + 1) * 2));
    s32 x = v->x;
    s32 z = v->z;
    s32 nx;
    s32 t;
    t  = (s32) (((s64) z * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    v->x = nx;
    t    = (s32) (((s64) x * s + 0x800) >> 12);
    t    = (s32) (((s64) z * c + 0x800) >> 12) - t;
    v->z = t;
}

void func_02031fb8(ds_ptr o) {
    ds_ptr mark;
    ds_ptr d_va;
    ds_ptr hi_va;
    ds_ptr lo_va;
    ds_ptr hit_va;
    Vec3 *d;
    Vec3 *hi;
    Vec3 *lo;
    Pair *hit;
    Vec3 tmp;
    Fx sz, sy, sx;
    Fx qz, qx;
    Rot rot;
    ds_ptr target;
    ds_ptr ent;
    s32 x, y, z;

    mark   = ds_stack_mark();
    d_va   = ds_stack_alloc(sizeof(Vec3));
    hi_va  = ds_stack_alloc(sizeof(Vec3));
    lo_va  = ds_stack_alloc(sizeof(Vec3));
    hit_va = ds_stack_alloc(sizeof(Pair));
    d      = DS_PTR(Vec3, d_va);
    hi     = DS_PTR(Vec3, hi_va);
    lo     = DS_PTR(Vec3, lo_va);
    hit    = DS_PTR(Pair, hit_va);

    switch (DS_FIELD_R(u8, o, OBJ_STATE)) {
    case 0:
        DS_VCALL(DS_FIELD_R(ds_ptr, o, OBJ_ENT), 0x24u,
                 void (*)(ds_ptr, u16, s32, s32, s32),
                 DS_FIELD_R(ds_ptr, o, OBJ_ENT), DS_FIELD_R(u16, o, OBJ_ANIM), 1, 0, 0);
        DS_FIELD_W(u8, o, OBJ_STATE, 1);
    case 1:
        break;
    default:
        ds_stack_restore(mark);
        return;
    }

    if (func_0204fa30((ds_ptr)((u32)DS_FIELD_R(ds_ptr, o, OBJ_ENT) + ENT_SUB40)) == 3) {
        DS_FIELD_W(u8, o, OBJ_FLAGS, DS_FIELD_R(u8, o, OBJ_FLAGS) | 1u);
        func_02004b78(DS_FIELD_R(ds_ptr, o, OBJ_ENT), 0x12);
        ds_stack_restore(mark);
        return;
    }

    target = DS_FIELD_R(ds_ptr, o, OBJ_TARGET);
    ent    = DS_FIELD_R(ds_ptr, o, OBJ_ENT);
    func_0201812c(ent, (ds_ptr)((u32)target + ENT_POS_X), 0);
    if (func_0200aef8((ds_ptr)((u32)ent + ENT_POS_X), (ds_ptr)((u32)target + ENT_POS_X),
                      DS_FIELD_R(s32, o, OBJ_RANGE)) == 0) {

        z = DS_FIELD_R(s32, target, ENT_POS_Z) - DS_FIELD_R(s32, ent, ENT_POS_Z);
        y = DS_FIELD_R(s32, target, ENT_POS_Y) - DS_FIELD_R(s32, ent, ENT_POS_Y);
        x = DS_FIELD_R(s32, target, ENT_POS_X) - DS_FIELD_R(s32, ent, ENT_POS_X);
        d->x = x;
        d->y = y;
        d->z = z;

        rot.z.v = 0;
        rot.x.v = 0;
        if (DS_FIELD_R(u16, o, OBJ_TURN) == 0) {
            if (x == 0 && y == 0 && z == 0) {
                vec_set(d, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
            } else {
                vec_normalize(d, d);
            }
            sx.v   = DS_FIELD_R(s32, o, OBJ_SPEED);
            d->x   = fx_mul_p(d->x, &sx);
            sy.v   = DS_FIELD_R(s32, o, OBJ_SPEED);
            d->y   = fx_mul_p(d->y, &sy);
            sz.v   = DS_FIELD_R(s32, o, OBJ_SPEED);
            d->z   = fx_mul_p(d->z, &sz);
        } else {
            qz.v    = d->z;
            qx.v    = d->x;
            rot.y.v = (u16)func_020985d8(qx.v, qz.v);
            func_02018210(ent, (u16)rot.y.v, DS_FIELD_R(u16, o, OBJ_TURN));
            vec_set(d, vec_init(&tmp, 0, 0, DS_FIELD_R(s32, o, OBJ_SPEED)));
            rot_y(d, DS_FIELD_R(u16, ent, ENT_YAW));
        }

        {
            s32 hz = DS_FIELD_R(s32, ent, ENT_POS_Z) + d->z;
            s32 hy = DS_FIELD_R(s32, ent, ENT_POS_Y) + d->y;
            s32 hx = DS_FIELD_R(s32, ent, ENT_POS_X) + d->x;
            hi->x = hx;
            hi->y = hy + 0x3000;
            hi->z = hz;
            lo->x = hi->x;
            lo->y = hi->y - 0xf000;
            lo->z = hi->z;
        }
        {
            ds_ptr cb = DS_FIELD_R(ds_ptr,
                                   DS_FIELD_R(ds_ptr, (ds_ptr)DS_ADDR(data_0210930c), 0x68u),
                                   0x384u);
            func_0204f9bc(hit_va, cb, lo_va, hi_va, 1);
        }
        if (hit->b >= 0x2000) {
            func_02032468(o);
            ds_stack_restore(mark);
            return;
        }

        {
            ds_ptr link   = DS_FIELD_R(ds_ptr, ent, ENT_LINK);
            s32 blocked = 0;
            if (link != 0u && DS_FIELD_R(u8, link, 0x26u) != 0) {
                blocked = 1;
            }
            if (!blocked) {
                func_02017ee4(ent, d_va, 0x4b);
            }
        }

        if (DS_FIELD_R(u16, o, OBJ_TIMER) != 0) {
            DS_FIELD_W(u16, o, OBJ_TIMER, DS_FIELD_R(u16, o, OBJ_TIMER) - 1);
            if (DS_FIELD_R(u16, o, OBJ_TIMER) == 0) {
                func_02032468(o);
            }
        }
        ds_stack_restore(mark);
        return;
    }
    func_02032468(o);
    ds_stack_restore(mark);
}
