/* Converted from lsw2-cpp (func_02031fb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u16 v;} HalfVal;

typedef union {
    s32 v;
} Fx;

typedef struct {
    HalfVal x;
    HalfVal y;
    HalfVal z;} Rot;

typedef struct {
    s32 a;
    s32 b;} Pair;

typedef struct {
    u8 pad0[0x26];
    u8 b26;} Link;

// Partial interface: only the slot used here (0x24) is called.
typedef struct Entity {
    ds_ptr vtable;
    u8 pad4[0x28];
    u8 pad30[0x10];
    u8 padbc[0xe];} Entity;

typedef struct {
    u8 pad0[4];
    ds_ptr ent;    /* +0x04 */
    u8 pad8[4];
    u8 flags;       /* +0x0c */
    u8 state;       /* +0x0d */
    u8 pade[2];
    ds_ptr target; /* +0x10 */
    s32 range;      /* +0x14 */
    Fx speed;       /* +0x18 */
    HalfVal turn;   /* +0x1c */
    u16 timer;      /* +0x1e */
    u16 anim;       /* +0x20 */} Obj;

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
    s32 sqrt;
    s64 div;

    t = (s64) s->x * s->x;
    t += (s64) s->y * s->y;
    t += (s64) s->z * s->z;

    DS_MMIO_W16(0x04000280u, 2);
    DS_MMIO_W64(0x04000290u, 1LL << 56);
    DS_MMIO_W64(0x04000298u, t);

    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);

    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    sqrt = (s32) DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000) {
    }
    div = (s64) DS_MMIO_R64(0x040002A0u);

    div *= sqrt;

    d->x = (s32) ((div * s->x + (1LL << 44)) >> 45);
    d->y = (s32) ((div * s->y + (1LL << 44)) >> 45);
    d->z = (s32) ((div * s->z + (1LL << 44)) >> 45);
}

static inline void rot_y(Vec3 *v, u16 a) {
    s32 i = (a >> 4) * 2;
    s32 s = *(s16 *) ((u8 *) DS_ADDR(data_020f88c4) + i * 2);
    s32 c = *(s16 *) ((u8 *) DS_ADDR(data_020f88c4) + (i + 1) * 2);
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
    Vec3 d;
    Vec3 hi;
    Vec3 lo;
    Vec3 tmp;
    Pair hit;
    Fx sz, sy, sx;
    Fx qz, qx;
    Rot rot;
    ds_ptr target;
    ds_ptr ent;
    s32 x, y, z;

    switch (o->state) {
    case 0:
        DS_VCALL(o->ent, 0x24u, void (*)(ds_ptr, u16, s32, s32, s32), o->ent, o->anim, 1, 0, 0);
        o->state = 1;
    case 1:
        break;
    default:
        return;
    }

    if (func_0204fa30(o->ent->sub40) == 3) {
        o->flags |= 1;
        func_02004b78(o->ent, 0x12);
        return;
    }

    target = o->target;
    func_0201812c(o->ent, &target->pos, 0);
    ent = o->ent;
    if (func_0200aef8(&ent->pos, &target->pos, o->range) == 0) {

    z   = target->pos.z;
    z  -= ent->pos.z;
    y   = target->pos.y - ent->pos.y;
    x   = ent->pos.x;
    x   = target->pos.x - x;
    d.x = x;
    d.y = y;
    d.z = z;

    rot.z.v = 0;
    rot.x.v = 0;
    if (o->turn.v == 0) {
        if (x == 0 && y == 0 && z == 0) {
            vec_set(&d, DS_ADDR(data_020ff9b4));
        } else {
            vec_normalize(&d, &d);
        }
        sx  = o->speed;
        d.x = fx_mul_p(d.x, &sx);
        sy  = o->speed;
        d.y = fx_mul_p(d.y, &sy);
        sz  = o->speed;
        d.z = fx_mul_p(d.z, &sz);
    } else {

        qz      = *(Fx *) &d.z;
        qx      = *(Fx *) &d.x;
        rot.y.v = func_020985d8(qx.v, qz.v);
        func_02018210(o->ent, rot.y, o->turn);
        vec_set(&d, vec_init(&tmp, 0, 0, o->speed.v));
        rot_y(&d, o->ent->yaw);
    }

{ s32 hz = ent->pos.z + d.z; s32 hy = ent->pos.y + d.y; s32 hx = ent->pos.x + d.x; hi.x = hx; hi.y = hy + 0x3000; hi.z = hz; lo.x = hi.x; lo.y = hi.y - 0xf000; lo.z = hi.z; }
    func_0204f9bc(&hit, *(void **) (*(u8 **) (DS_ADDR(data_0210930c) + 0x68) + 0x384), &lo, &hi, 1);
    if (hit.b >= 0x2000) {
        func_02032468(o);
        return;
    }

    {
        ds_ptr e   = o->ent;
        s32 blocked = 0;
        if (e->link != 0 && e->link->b26 != 0) {
            blocked = 1;
        }
        if (!blocked) {
            func_02017ee4(e, &d, 0x4b);
        }
    }

    if (o->timer != 0) {
        o->timer--;
        if (o->timer == 0) {
            func_02032468(o);
        }
    }
    return;
    }
    func_02032468(o);
}
