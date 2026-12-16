/* Converted from lsw2-cpp (func_0203764c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0203764c (2712 bytes).
 *
 * func_0203764c(obj) resets an actor controller: restores the default
 * animation/sound for the actor type, refreshes per-slot state, resets the
 * velocity and, for player 1, converts a stored amount into 1000/500/100
 * coin pickups spawned from a point in front of the actor.
 */
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;

typedef struct {
    s32 value;
} Fixed;

typedef struct {
    Fixed x, y, z;
} Scale;

typedef struct Actor {
    u8 pad0[0x8];
    s32 flags;
    u16 kind;
    u8 padE[0x52];
    Vec v60;
    u8 pad6C[0x18];
    s32 f84;
    u8 pad88[0x4];
    u8 mtx[0x24];
    Vec pos;
    Scale scale;
    u8 rot[0x8];
    u8 dirty;
    u8 fd1;
    u8 padD2[0x2];
    ds_ptr sub;
    u8 fd8[0xa8];
    u16 type;
    u8 pad182[0x458];
    u8 f5da;
    u8 pad5DB[0xe0];
    u8 f6bb;
} Actor;

typedef struct {
    u8 pad0[0x4];
    ds_ptr actor;
    u8 pad8[0x5];
    u8 state;
    u8 padE[0x4];
    u8 f12;
} Obj;

typedef struct {
    u16 anim;
    u8 pad2[0x16];
} AnimEntry;

typedef struct {
    u8 pad0[0x3];
    u8 item;
    u8 pad4;
} CharEntry;

typedef struct {
    u8 pad0[0x28];
    u8 f28;
} ItemInfo;

typedef void (*ActorSetAnimFn)(ds_ptr self, s32 anim, s32 flag);
typedef void (*ActorF34Fn)(ds_ptr self, s32 arg);
typedef void (*ActorF24Fn)(ds_ptr self, s32 a1, s32 a2, s32 a3, s32 a4);
typedef void (*SubF8Fn)(ds_ptr self, s32 arg1, s32 a2, s32 a3, u8 a4);

static inline void VecSub(const Vec *a, const Vec *b, Vec *out) {
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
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

static inline s32 multiplyFixed(s32 value, Fixed scale) {
    return (s32) (((s64) value * scale.value + 0x800) >> 12);
}

static inline void scaleVector(Vec *v, const Fixed *s) {
    Fixed x = *s;
    v->x = multiplyFixed(v->x, x);
    Fixed y = *s;
    v->y = multiplyFixed(v->y, y);
    Fixed z = *s;
    v->z = multiplyFixed(v->z, z);
}

static inline void VecNormalize(Vec *v) {
    s64 t;
    s32 sqrt_v;
    u32 lo;
    s32 hi;
    s64 div;

    if (v->x == 0 && v->y == 0 && v->z == 0) {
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
    sqrt_v = (s32) DS_MMIO_R32(DS_REG_SQRT_RESULT);

    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    lo  = DS_MMIO_R32(DS_REG_DIV_RESULT);
    hi  = (s32) DS_MMIO_R32(DS_REG_DIV_RESULT + 4u);
    div = (s64) (((u64) (u32) hi << 32) | (u64) lo);

    div *= sqrt_v;

    v->x = (s32) ((div * v->x + ((s64) 1 << 44)) >> 45);
    v->y = (s32) ((div * v->y + ((s64) 1 << 44)) >> 45);
    v->z = (s32) ((div * v->z + ((s64) 1 << 44)) >> 45);
}

static inline void ActorLocalToWorld(ds_ptr a_va, ds_ptr in_va, ds_ptr out_va) {
    Actor *a = DS_PTR(Actor, a_va);
    Vec *in  = DS_PTR(Vec, in_va);
    Vec *out = DS_PTR(Vec, out_va);

    if (a->dirty) {
        a->fd1   = 1;
        a->dirty = 0;
        func_01ffa6f8(a_va + 0x8cu, a_va + 0xc8u);
    }
    func_01ffa958(out_va, a_va + 0x8cu, in_va);
    if (a->scale.x.value != 0x1000 || a->scale.y.value != 0x1000 || a->scale.z.value != 0x1000) {
        Fixed x = a->scale.x;
        out->x  = multiplyFixed(out->x, x);
        Fixed y = a->scale.y;
        out->y  = multiplyFixed(out->y, y);
        Fixed z = a->scale.z;
        out->z  = multiplyFixed(out->z, z);
    }
    out->x += a->pos.x;
    out->y += a->pos.y;
    out->z += a->pos.z;
    DS_UNUSED(in);
}

void func_0203764c(ds_ptr obj_va) {
    ds_ptr mark     = ds_stack_mark();
    Obj *obj        = DS_PTR(Obj, obj_va);
    ds_ptr actor_va = obj->actor;
    Actor *a        = DS_PTR(Actor, actor_va);
    ds_ptr sub_va   = actor_va + 0xd4u;

    ds_ptr tmp_va   = ds_stack_alloc((u32) sizeof(Vec));
    ds_ptr tmp2_va  = ds_stack_alloc((u32) sizeof(Vec));
    ds_ptr pos_va   = ds_stack_alloc((u32) sizeof(Vec));
    Vec *pos        = DS_PTR(Vec, pos_va);
    ds_ptr vel_va   = ds_stack_alloc((u32) sizeof(Vec));
    Vec *vel        = DS_PTR(Vec, vel_va);
    ds_ptr rnd_va   = ds_stack_alloc((u32) sizeof(Fixed));
    Fixed *rnd      = DS_PTR(Fixed, rnd_va);
    ds_ptr base_va  = ds_stack_alloc((u32) sizeof(Vec));
    Vec *base       = DS_PTR(Vec, base_va);
    ds_ptr pt_va    = ds_stack_alloc((u32) sizeof(Vec));
    Vec *pt         = DS_PTR(Vec, pt_va);
    ds_ptr dir_va   = ds_stack_alloc((u32) sizeof(Vec));
    Vec *dir        = DS_PTR(Vec, dir_va);
    ds_ptr off_va   = ds_stack_alloc((u32) sizeof(Vec));
    Vec *off        = DS_PTR(Vec, off_va);

    u32 anim;
    s32 snd;
    s32 i;
    s32 j;
    s32 n;
    u8 c;
    s32 counts[3];
    Fixed speed;
    s32 amount;
    s32 rem;
    ds_ptr res;
    s32 item;

    obj->state = 0;
    anim       = 0x201u;
    snd        = 0x1e;
    if (a->type == 0x11u) {
        c = a->f6bb;
        if ((c <= 0x48u || c > 0x4eu) && c != 0x48u) {
            DS_VCALL(actor_va, 0x30, ActorSetAnimFn, actor_va,
                     (s32) DS_PTR(AnimEntry, DS_ADDR(data_020ef57c) + (u32) c * 0x18u)->anim, 0);
            func_020ab40c((s32) (actor_va + 0xd8u), (u16) func_0201ca1c(a->type));
            func_0201c778(tmp_va);
            func_02006220(actor_va, tmp_va);
            func_020ab574(actor_va + 0xd8u, tmp_va, 1);
        }
    }

    if (a->kind == 2u && func_02062b3c(0x32u) != 0) {
        pos->x = a->pos.x;
        pos->y = a->pos.y;
        pos->z = a->pos.z;
        pos->y += 0x9000;
        vel->x = DS_GLOBAL(Vec, data_020ff9b4).x;
        vel->y = DS_GLOBAL(Vec, data_020ff9b4).y;
        vel->z = DS_GLOBAL(Vec, data_020ff9b4).z;
        func_02007f24(rnd_va, -0.75);
        vel->y = rnd->value;
        func_02094bf0(DS_ADDR(data_021093b0), pos_va, vel_va, 3);
    }

    switch (a->type) {
        case 5:
            anim = 0x203u;
            break;
        case 11:
            anim = 0x204u;
            break;
        case 20:
            anim = 0x20bu;
            break;
        case 21:
            anim = 0x20cu;
            break;
        case 7:
            anim = 0x21au;
            break;
        case 1:
            anim = 0x205u;
            break;
        case 2:
        case 3:
            func_0201c778(tmp2_va);
            DS_VCALL(actor_va, 0x30, ActorSetAnimFn, actor_va, 0, 0);
            func_020ab40c((s32) (actor_va + 0xd8u), (u16) func_0201ca1c(a->type));
            func_02006220(actor_va, tmp2_va);
            func_020ab574(actor_va + 0xd8u, tmp2_va, 1);
            DS_VCALL(actor_va, 0x34, ActorF34Fn, actor_va, 1);
            anim = 0x201u;
            break;
        case 8:
            anim = 0x202u;
            break;
        case 22:
        case 23:
        case 24:
        case 25:
        case 26:
        case 27:
        case 28:
        case 31:
        case 34:
        case 35:
            anim = 0x21bu;
            snd  = 0xbc;
            break;
        case 10:
            anim = 0x206u;
            snd  = 0xbc;
            break;
        case 32:
        case 33:
            anim = 0x21au;
            snd  = 0x9f;
            break;
        case 18:
            anim = 0x207u;
            snd  = 0xc9;
            break;
        case 19:
            anim = 0x208u;
            break;
        case 12:
            anim = 0x209u;
            break;
        case 13:
            anim = 0x20au;
            snd  = 0xc9;
            break;
        case 4:
            anim = 0x276u;
            snd  = 0x7a;
            break;
        case 6:
            anim = 0x276u;
            break;
        case 29:
        case 30:
            anim = 0x276u;
            snd  = 0xc9;
            break;
        case 9:
            anim = 0x21au;
            break;
        case 17:
            obj->f12 = 1;
            snd      = 0x3b;
            game_actor_clear_slot_flag((s32) actor_va, 2);
            game_actor_clear_slot_flag((s32) actor_va, 3);
            break;
    }

    switch ((u32) a->f6bb) {
        case 0x11:
            snd = 0x3b;
            break;
        case 0x1f:
            snd = 0x4b;
            break;
        case 0x35:
        case 0x36:
            snd = 0x7a;
            break;
        case 0x42:
            snd = 0xb2;
            break;
        case 0x10:
        case 0x43:
            snd = 0x2d;
            break;
    }

    switch (anim) {
        case 0x201u:
        case 0x202u:
            break;
        default:
            func_0200ca38((s32) actor_va);
            break;
        case 0x21au:
        case 0x21bu:
            switch (func_02093fa8(game_world_get_level_id(DS_ADDR(data_0210930c)))) {
                case 0:
                case 1:
                    anim = 0x21au;
                    break;
                case 2:
                    anim = 0x21bu;
                    break;
            }
            break;
    }

    if (anim != 0x276u && obj->f12 == 0u) {
        DS_VCALL(actor_va, 0x30, ActorSetAnimFn, actor_va, (s32) anim, 1);
        a->flags &= ~0x4000;
        DS_VCALL(actor_va, 0x34, ActorF34Fn, actor_va, 1);
    }

    for (i = 0; i < 12; i++) {
        if (i != 2 && i != 3) {
            game_actor_clear_slot_flag((s32) actor_va, i);
        }
    }

    {
        const CharEntry *e = DS_PTR(CharEntry, DS_ADDR(data_020eebb8) + (u32) a->f6bb * 5u);
        item               = (s32) e->item;
    }
    if (item != 0xfa && DS_PTR(ItemInfo, func_0208dad8((u32) item))->f28 != 0u) {
        res = func_02010c0c(DS_ADDR(data_020eb7b8) + (u32) a->type * 8u, 0x78);
        if (res != 0u) {
            DS_VCALL(sub_va, 0x08u, SubF8Fn, sub_va, (s32) res, 0, 1, 0u);
        }
    }

    if (obj->f12 == 0u) {
        DS_VCALL(actor_va, 0x24, ActorF24Fn, actor_va, 0x35, 0, 1, 0);
        if (snd != 0xc9) {
            if (a->f5da == DS_PTR(u8, DS_ADDR(data_021027f8))[0x2a]) {
                game_audio_play_sfx(snd, 0);
            } else {
                (void) func_020b95bc((u16) snd, actor_va);
            }
        }
    }

    VecCopy(DS_PTR(Vec, DS_ADDR(data_020ff9b4)), &a->v60);
    a->flags |= 0x800;
    a->f84 = 0x1d;
    if (a->kind != 1u) {
        ds_stack_restore(mark);
        return;
    }

    if (func_02093fd0(game_world_get_level_id(DS_ADDR(data_0210930c))) != 0x10u) {
        n = (s32) ((u32) game_save_get_level_studs(DS_ADDR(data_02104d94) + (u32) a->f5da * 0x0cu) << 12);
        if (n > 0) {
            if (n <= 0x1f4000) {
                n = 0x64000;
            } else {
                n = (s32) (((s64) n * 0x199 + 0x800) >> 12);
                n -= ((n >> 12) % 100) << 12;
            }

            base->x = a->pos.x;
            base->y = a->pos.y;
            base->z = a->pos.z;
            off->x  = 0;
            off->y  = 0;
            off->z  = 0x1000;
            ActorLocalToWorld(actor_va, off_va, pt_va);
            VecSub(pt, base, dir);
            VecNormalize(dir);

            speed.value = 0x2000;
            scaleVector(dir, &speed);
            base->y += 0x8000;
            amount    = n >> 12;
            counts[2] = amount / 1000;
            rem       = amount - counts[2] * 1000;
            counts[1] = rem / 500;
            counts[0] = (rem - counts[1] * 500) / 100;

            for (s32 k = 0; k < 3; k++) {
                for (j = 0; j < counts[k]; j++) {
                    func_02094bf0(DS_ADDR(data_021093b0), base_va, dir_va, k);
                }
            }
            game_save_add_studs(DS_ADDR(data_02104d94) + (u32) a->f5da * 0x0cu, -amount);
        }
    }
    func_020380e4(obj_va);
    ds_stack_restore(mark);
}
