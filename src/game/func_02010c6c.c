/* Converted from lsw2-cpp (func_02010c6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 v;
} Fx;

typedef struct {
    u16 v;
} Angle;

typedef struct {
    Angle x, y, z, w;
} Rot;

typedef struct {
    s32 m[18];
} Mtx;

typedef struct Sub {
    u8 pad0[0x4];
    Vec3 pos;
    u8 pad10[0x26 - 0x10];
    u8 active;
} Sub;

typedef struct {
    u8 pad0[0x20];
    ds_ptr sub;
    u8 pad24[0xb0 - 0x24];
    Vec3 pos;
} Target;

typedef struct {
    u8 pad0[0x28];
    Angle x, y, z;
} RotSrc;

typedef struct Obj {
    ds_ptr vtable;
    u8 pad4[0x8 - 0x4];
    u32 flags;
    u16 mode;
    u8 pade[0x30 - 0xe];
    ds_ptr rot_src;
    u8 pad34[0xb0 - 0x34];
    Vec3 pos;
    Vec3 scale;
    Rot rot;
    u8 padd0[0x182 - 0xd0];
    u16 kind;
    u8 pad184[0x5da - 0x184];
    u8 player;
} Obj;

typedef struct {
    u8 pad0[0x60];
    Vec3 vel;
    u8 pad6c[0x1bc - 0x6c];
    s32 id;
    u8 f1c0;
    u8 pad1c1;
    u8 f1c2;
} Spawn;

typedef struct {
    Vec3 pos;
    u16 yaw, pitch;
    u8 id;
    u8 pad11[0x1c - 0x11];
} Msg;

typedef struct {
    u8 pad0[0xc28];
    u8 fc28;
} Cfg;

static inline const Vec3 *sub_pos(const Sub *s) {
    return &s->pos;
}

static inline void vec_copy(Vec3 *d, const Vec3 *s) {
    s32 x = s->x;
    s32 y = s->y;
    s32 z = s->z;
    d->z = z;
    d->y = y;
    d->x = x;
}

static inline void vec_sub(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    r->x = x;
    r->y = y;
    r->z = z;
}

static inline void angle_set(Angle *d, Angle s) {
    d->v = s.v;
}

static inline s16 atan_raw(Fx a, s32 b) {
    return func_020985d8(a.v, b);
}

static inline Angle fx_atan2(Fx a, Fx b) {
    Angle r;
    r.v = (u16) atan_raw(a, b.v);
    return r;
}

static inline Angle fx_atan2_neg(Fx a, s32 b) {
    Angle r;
    r.v = (u16) -(s32) atan_raw(a, b);
    return r;
}

static inline s32 fx_val(Fx r) {
    return r.v;
}

/* Rotates (x, z) of v about the Y axis by a using the sin/cos table, 20.12 rounding. */
static inline void vec_roty(Vec3 *v, u16 a) {
    s16 *table = DS_PTR(s16, DS_ADDR(data_020f88c4));
    u32 idx = ((u32) a >> 4) * 2u;
    s32 sn = table[idx];
    s32 cs = table[idx + 1u];
    s32 x = v->x;
    s32 z = v->z;
    s32 nx;
    s32 t;

    t = (s32) (((s64) z * sn + 0x800) >> 12);
    nx = (s32) (((s64) x * cs + 0x800) >> 12);
    nx += t;
    v->x = nx;
    t = (s32) (((s64) x * sn + 0x800) >> 12);
    t = (s32) (((s64) z * cs + 0x800) >> 12) - t;
    v->z = t;
}

static inline s32 obj_id(ds_ptr o) {
    return DS_VCALL(o, 0x08u, s32 (*)(ds_ptr), o);
}

enum { LEN_MIN = 0x199 };
enum { SQRT_BUSY = 0x8000 };
enum { KIND_66 = 0x66 };
enum { TYPE_D = 0xd };
enum { FX_ONE = 0x1000 };

ds_ptr func_02010c6c(ds_ptr obj, s32 type, s32 arg2, s32 arg3, s32 arg4,
                     ds_ptr pos_va, ds_ptr target_va, u8 arg7) {
    Obj *o = DS_PTR(Obj, obj);
    Vec3 *pos = (pos_va != 0u) ? DS_PTR(Vec3, pos_va) : NULL;
    Target *target = (target_va != 0u) ? DS_PTR(Target, target_va) : NULL;
    ds_ptr mark, mtx1_va, mtx2_va, tpos_va, diff_va, scale_va;
    ds_ptr msg_va, rot_va, len_va, fy_va, fz_va;
    Rot *rot;
    Fx *len;
    Vec3 *tpos, *diff, *scale;
    s32 *fy, *fz;
    Msg *msg;
    s32 fy_v, fz_v;
    u8 local;

    mark = ds_stack_mark();
    mtx1_va = ds_stack_alloc((u32) sizeof(Mtx));
    mtx2_va = ds_stack_alloc((u32) sizeof(Mtx));
    tpos_va = ds_stack_alloc((u32) sizeof(Vec3));
    diff_va = ds_stack_alloc((u32) sizeof(Vec3));
    scale_va = ds_stack_alloc((u32) sizeof(Vec3));
    msg_va = ds_stack_alloc((u32) sizeof(Msg));
    rot_va = ds_stack_alloc((u32) sizeof(Rot));
    len_va = ds_stack_alloc((u32) sizeof(Fx));
    fy_va = ds_stack_alloc((u32) sizeof(s32));
    fz_va = ds_stack_alloc((u32) sizeof(s32));

    rot = DS_PTR(Rot, rot_va);
    len = DS_PTR(Fx, len_va);
    tpos = DS_PTR(Vec3, tpos_va);
    diff = DS_PTR(Vec3, diff_va);
    scale = DS_PTR(Vec3, scale_va);
    fy = DS_PTR(s32, fy_va);
    fz = DS_PTR(s32, fz_va);
    msg = DS_PTR(Msg, msg_va);

    rot->x = o->rot.x;
    rot->y = o->rot.y;
    rot->z = o->rot.z;
    rot->w = o->rot.w;
    local = 0;
    if ((o->mode == 1) && (func_0204a880((ds_ptr) ((u32) obj + 0x5ceu)) != 0)) {
        local = 1;
    }

    if (target != NULL) {
        s32 has = 0;
        Sub *sub;

        vec_copy(tpos, &target->pos);
        sub = (target->sub != 0u) ? DS_PTR(Sub, target->sub) : NULL;
        if ((sub != NULL) && (sub->active != 0)) {
            has = 1;
        }
        if (has) {
            vec_copy(tpos, sub_pos(sub));
        }
        vec_sub(diff, tpos, pos);
        func_020111c4(len_va, diff_va);
        if (fx_val(*len) >= LEN_MIN) {
            s32 mag;
            u64 xz_sq;
            Fx dx, dy, dz;

            dx.v = diff->x;
            dy.v = diff->y;
            dz.v = diff->z;
            angle_set(&rot->y, fx_atan2(dx, dz));
            xz_sq = (u64) ((s64) diff->z * diff->z + (s64) diff->x * diff->x);
            DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
            DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) (xz_sq << 2));
            DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (xz_sq >> 30));
            while ((DS_MMIO_R16(DS_REG_SQRTCNT) & SQRT_BUSY) != 0u) {
            }
            mag = ((s32) DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
            angle_set(&rot->x, fx_atan2_neg(dy, mag));
        }
    }

    if (arg2 != 0) {
        func_02098478((ds_ptr) ((u32) rot_va + 2u), (u32) arg2);
    }
    if (o->kind == KIND_66) {
        RotSrc *src = DS_PTR(RotSrc, o->rot_src);
        angle_set(&rot->x, src->x);
        angle_set(&rot->y, src->y);
        angle_set(&rot->z, src->z);
    }

    if (((DS_GLOBAL(s32, data_027e02a8) & 0x40) == 0) || (arg7 != 0)) {
        if (type == TYPE_D) {
            ds_ptr e = func_0205e80c(0x1e0u, 3u, 4);
            Spawn *sp;
            Vec3 ev;

            if (e != 0u) {
                scale->x = FX_ONE;
                scale->y = FX_ONE;
                scale->z = FX_ONE;
                func_020accac(mtx1_va, pos_va, rot_va, scale_va);
                e = func_0200cb48(e, 0x226, 0, mtx1_va);
            }
            sp = DS_PTR(Spawn, e);
            sp->f1c2 = 1;
            if (local) {
                sp->f1c0 = 1;
                sp->id = (s32) o->player;
            } else {
                sp->id = obj_id(obj);
            }
            func_02007f24(fz_va, 2.8);
            func_02007f24(fy_va, 1.0);
            fy_v = *fy;
            fz_v = *fz;
            ev.x = 0;
            ev.y = fy_v;
            ev.z = fz_v;
            vec_roty(&ev, rot->y.v);
            *DS_PTR(Vec3, (ds_ptr) ((u32) e + 0x60u)) = ev;
            func_0200d4c8(e, (ds_ptr) ((u32) obj + 0xb0u));
            ds_stack_restore(mark);
            return 0;
        } else {
            ds_ptr e = func_0205e80c(0x1d4u, 3u, 4);
            Spawn *sp;
            s32 flag = 1;

            if (e != 0u) {
                func_020accac(mtx2_va, pos_va, rot_va, (ds_ptr) ((u32) obj + 0xbcu));
                if ((o->flags & 0x80000000u) != 0u) {
                    flag = 0;
                }
                e = func_020187d0(e, type, arg3, local, flag, mtx2_va, target_va);
            }
            func_02018ad8(e, 1);
            sp = DS_PTR(Spawn, e);
            if (local) {
                sp->id = arg4;
            } else {
                sp->id = obj_id(obj);
            }
            ds_stack_restore(mark);
            return e;
        }
    }

    if (DS_GLOBAL(Cfg, data_02106d90).fc28 != 0) {
        s32 id = obj_id(obj);
        u8 r = func_0208d294(DS_ADDR(data_02107950), (u32) id,
                             (ds_ptr) ((u32) obj + 0xbcu),
                             rot->x.v, rot->y.v,
                             (u8) type, (u8) arg3, (u8) arg4,
                             (u8) (o->mode == 1));
        ds_ptr hook = DS_FIELD_R(ds_ptr, DS_ADDR(data_021092f4), 0);
        if (DS_VCALL(hook, 0x1cu, s32 (*)(ds_ptr), hook) == 0) {
            Vec3 *mp = &msg->pos;
            mp->x = pos->x;
            mp->y = pos->y;
            mp->z = pos->z;
            msg->yaw = rot->y.v;
            msg->pitch = rot->x.v;
            msg->id = r;
            func_020b04f0(DS_ADDR(data_0210794c), 0xe, msg_va, 0xff);
        }
    }
    ds_stack_restore(mark);
    return 0;
}
