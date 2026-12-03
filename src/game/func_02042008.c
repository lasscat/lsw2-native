/* Converted from lsw2-cpp (func_02042008) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

struct Fx {
    s32 v;
    Fx() {}
    Fx(s32 a) {
        v = a;
    }
    s32 Get() const {
        return v;
    }
    bool operator<(const Fx &o) const {
        return v < o.v;
    }
};

struct Vec3 {
    Fx x;
    Fx y;
    Fx z;
    Vec3() {}
    Vec3(s32 ax, s32 ay, s32 az) {
        x.v = ax;
        y.v = ay;
        z.v = az;
    }
    Vec3(const Vec3 &o) {
        x.v = o.x.v;
        y.v = o.y.v;
        z.v = o.z.v;
    }
    Vec3 &operator=(const Vec3 &o) {
        if (this != &o) {
            x.v = o.x.v;
            y.v = o.y.v;
            z.v = o.z.v;
        }
        return *this;
    }
    s32 operator!=(const Vec3 &o) const {
        if (x.v != o.x.v || y.v != o.y.v || z.v != o.z.v) {
            return 1;
        }
        return 0;
    }
    Vec3 operator-(const Vec3 &b) const {
        Vec3 r;
        r.z.v = z.v - b.z.v;
        r.y.v = y.v - b.y.v;
        r.x.v = x.v - b.x.v;
        return r;
    }
    Vec3 operator+(const Vec3 &b) const {
        return Vec3(x.v + b.x.v, y.v + b.y.v, z.v + b.z.v);
    }
};

typedef struct {
    s32 z;} ZVec;

typedef struct {
    u16 v;} Ang;

struct Hit {
    s32 a;
    s32 b;
    Hit() {}
    s32 Value() const {
        return b;
    }
};

typedef struct Zone {
    u32 f0;
    Vec3 center;
    Fx radius2;} Zone;

typedef struct Actor {
    ds_ptr vtable;
    u8 pad04[0xb0 - 0x4];
    Vec3 pos;
    u8 padbc[0xca - 0xbc];
    u16 yaw;
    u8 padcc[0xd0 - 0xcc];
    u8 yawDirty;
    u8 posDirty;
    u8 padd2[0x14e - 0xd2];
    u16 bit0 : 1;
    u16 bit1 : 1;
    u16 bitrest : 14;
    u8 pad150[0x182 - 0x150];
    u16 anim;
    u8 pad184[0x6b0 - 0x184];
    ds_ptr zone;} Actor;

typedef struct {
    s32 state;
    ds_ptr owner;
    ds_ptr actor;
    Vec3 pos;
    s32 timer;
    ds_ptr parts[2];
    s32 charge;
    s32 node;} State;

typedef struct {
    ds_ptr vtbl;
    ds_ptr parent;
    u32 f8;
    u8 flags;
    u8 fd;
    ds_ptr st;} Ctrl;

typedef struct {
    u8 pad0[0x384];
    ds_ptr world;} Level;

typedef struct {
    u8 pad0[0x4c];
    ds_ptr player;
    u8 pad50[0x68 - 0x50];
    ds_ptr level;} Game;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x.v = s->x.v;
        d->y.v = s->y.v;
        d->z.v = s->z.v;
    }
}

static inline void vec_init(Vec3 *r, s32 x, s32 y, s32 z) {
    r->x.v = x;
    r->y.v = y;
    r->z.v = z;
}

static inline s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    return !(a->x.v == b->x.v && a->y.v == b->y.v && a->z.v == b->z.v);
}

static inline void vec_sub(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z.v - b->z.v;
    s32 y = a->y.v - b->y.v;
    s32 x = a->x.v - b->x.v;
    r->x.v = x;
    r->y.v = y;
    r->z.v = z;
}

static inline void vec_add(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    r->z.v = a->z.v + b->z.v;
    r->y.v = a->y.v + b->y.v;
    r->x.v = a->x.v + b->x.v;
}

static inline Ang fx_atan2(Fx x, Fx z) {
    Ang r;
    r.v = func_020985d8(x.Get(), z.Get());
    return r;
}

static inline Ang vec_yaw(const Vec3 &v) {
    return fx_atan2(v.x, v.z);
}

static inline s32 vec_y(const Vec3 &v) {
    return v.y.v;
}

static inline void actor_call(ds_ptr a, s32 id, s32 b, s32 c) {
    DS_VCALL(a, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), a, id, b, c, 0);
}

static inline void actor_set_yaw(ds_ptr a, Ang yaw) {
    if (a->yaw != yaw.v) {
        a->yaw = yaw.v;
        a->yawDirty = 1;
    }
}

static inline void actor_set_pos(ds_ptr a, const Vec3 *p) {
    if (a->pos != *p) {
        a->pos = *p;
        a->posDirty = 1;
    }
}

static inline void actor_rise(ds_ptr a, s32 y) {
    y += DS_ADDR(data_020fe208)[1];
    Vec3 v(a->pos.x.v, y, a->pos.z.v);
    actor_set_pos(a, &v);
}

static inline void actor_set_pos_xyz(ds_ptr a, s32 x, s32 y, s32 z) {
    Vec3 v(x, y, z);
    actor_set_pos(a, &v);
}

static inline void actor_step(ds_ptr b, const Vec3 *p, const Vec3 *n) {
    s32 spd = DS_ADDR(data_020fe208)[2];
    Vec3 v(p->x.v + (s32) (((s64) n->x.v * spd + 0x800) >> 12),
           p->y.v + (s32) (((s64) n->y.v * spd + 0x800) >> 12),
           p->z.v + (s32) (((s64) n->z.v * spd + 0x800) >> 12));
    actor_set_pos(b, &v);
}

static inline ds_ptr state_actor(const State *st) {
    return st->actor;
}

static inline s32 can_see_player(const State *st) {
    s32 seen = 0;

    if (func_02029324(st->actor, data_0210930c.player) < DS_GLOBAL(Fx, data_020fdbb4)) {
        Vec3 from = func_02029398(st->actor);
        Vec3 d = func_02029398(DS_GLOBAL(Game, data_0210930c).player) - from;
        if (func_01ff97c4(DS_GLOBAL(Game, data_0210930c).level->world, from, d, 0).Value() >= 0x2000) {
            seen = 1;
        }
    }
    return seen;
}

static inline s32 should_attack(State *st) {
    s32 r = 0;
    if (func_0202925c(st->charge)) {
        if (can_see_player(st)) {
            r = 1;
        }
    }
    return r;
}

static inline s32 fx_sqrt(Fx a) {
    return FX_Sqrt(a.v);
}

static inline Fx fx_mul(s32 a, s32 b) {
    return Fx((s32) (((s64) a * b + 0x800) >> 12));
}

static inline Vec3 pick_target(State *st) {
    ds_ptr a = st->actor;
    Zone *z = a->zone;

    if (z == 0) {
        return a->pos;
    } else {
        Ang ang;
        Vec3 v0;
        Vec3 v1;
        s32 r;

        r = func_02062ae4((u16) fx_sqrt(z->radius2));
        Fx rr = fx_mul(r, r);
        ang.v = func_02062ae4(0xffff);
        Vec3 zero(0, 0, 0);
        func_02042cdc(&v0, &zero, rr);
        func_02028fb0(&v1, &v0, ang);
        return func_0200d6d0(z->center, st->actor->pos.y.v) + v1;
    }
}

static inline void wander(State *st) {
    st->state = 1;
    st->pos = pick_target(st);
    actor_call(st->actor, 0xbf, 1, 1);
}

static inline void start_attack(State *st) {
    if (st->state != 3 && !func_02028534(&st->node)) {
        st->state = 3;
        func_02004acc(st->actor);
        actor_call(st->actor, 0xbe, 0, 1);
        func_02029488(st->actor, 7);
    }
}

static inline void delete_part(void *p) {
    if (p != 0) {
        func_0202897c(p);
        func_0205e84c(p);
    }
}

static inline s32 any_part(State *st) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (st->parts[i] != 0) {
            return 1;
        }
    }
    return 0;
}

static inline void move_toward(State *st) {
    ds_ptr a = st->actor;
    Vec3 dv;
    Vec3 n;

    vec_sub(&dv, &st->pos, &a->pos);
    func_0200ad80(&n, &dv);
    actor_step(st->actor, &a->pos, &n);
}

static inline void face_player(State *st) {
    Vec3 d = func_0202934c(DS_GLOBAL(Game, data_0210930c).player) - func_0202934c(st->actor);
    actor_set_yaw(st->actor, vec_yaw(d));
}

void func_02042008(ds_ptr self_va) {
    Ctrl *self = (self_va != 0u) ? DS_PTR(Ctrl, self_va) : NULL;
    State *st = self->st;

    if (func_02028534(&st->node)) {
        func_02028550(&st->node);
        if (!func_02028534(&st->node)) {
            actor_call(st->actor, 0xbd, 1, 1);
        }
    } else {
        if (st->state != 0) {
            st->charge += 0x14000;
        }
        face_player(st);

        switch (st->state) {
        case 0: {
            ds_ptr a = st->actor;
            s32 y = vec_y(a->pos);
            if (y >= st->pos.y.v) {
                wander(st);
            } else {
                actor_set_pos_xyz(a, a->pos.x.v, a->pos.y.v + DS_ADDR(data_020fe208)[1], a->pos.z.v);
            }
            break;
        }
        case 1: {
            ds_ptr a = st->actor;
            s64 t;
            s32 dist;
            s32 dx = a->pos.x.v - st->pos.x.v;
            s32 dy = a->pos.y.v - st->pos.y.v;
            s32 dz = a->pos.z.v - st->pos.z.v;
            t = (s64) dz * dz;
            t += (s64) dx * dx + (s64) dy * dy;
            DS_MMIO_W16(0x040002B0u, 1);
            DS_MMIO_W64(0x040002B8u, t << 2);
            while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
            }
            dist = ((s32) DS_MMIO_R32(0x040002B4u) + 1) >> 1;
            if (dist <= 0x1000) {
                st->timer = func_02062a7c(0x18, 0x28);
                st->state = 2;
            } else if (should_attack(st)) {
                start_attack(st);
            } else {
                move_toward(st);
            }
            break;
        }
        case 2:
            if (should_attack(st)) {
                start_attack(st);
            } else if (--st->timer <= 0) {
                wander(st);
            }
            break;
        case 3: {
            ds_ptr a;
            st->charge = 0;
            func_0202915c(st->actor, data_0210930c.player);
            a = state_actor(st);
            if (a->anim == 0xbe && a->bit1 != 1) {
                s32 seen = 0;
                if (func_02029324(st->actor, data_0210930c.player) < DS_GLOBAL(Fx, data_020fdbb4)) {
                    Vec3 from = func_02029398(st->actor);
                    Vec3 d = func_02029398(DS_GLOBAL(Game, data_0210930c).player) - from;
                    if (func_01ff97c4(DS_GLOBAL(Game, data_0210930c).level->world, from, d, 0).Value() >= 0x2000) {
                        seen = 1;
                    }
                }
                if (seen) {
                    goto attack;
                }
            }
            {
                u32 i;
                a = st->actor;
                if (a->anim == 0xbe) {
                    actor_call(a, 0, 1, 1);
                }
                for (i = 0; i < 2; i++) {
                    if (st->parts[i] != 0) {
                        delete_part(st->parts[i]);
                        st->parts[i] = 0;
                    }
                }
                wander(st);
            }
            break;
        attack:
            if (any_part(st)) {
                u32 i;
                for (i = 0; i < 2; i++) {
                    func_020289dc(st->parts[i]);
                }
            }
            break;
        }
        }
    }
    if (self->flags & 2) {
        func_0204a62c((u8 *) self->parent + 0x5ce, self->parent);
    }
}
