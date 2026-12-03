/* Converted from lsw2-cpp (func_02029f34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;} Fx;

typedef struct {
    u16 v;} Angle;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} Vec;

typedef struct {
    u8 pad0[0x14];
    Vec pos;} PathPoint;

typedef struct {
    u8 idx;
    ds_ptr info;} PathNode;

typedef struct {
    ds_ptr points;
    PathNode nodes[10];
    u8 active;
    u8 count;
    u8 cur;
    Vec home;
    Vec target;
    Vec pos;
    Vec last;
    u8 pad88[8];
    u8 arrived;
    u8 triggered;
    u8 wait;} Follower;

typedef struct {
    u8 on;
    u8 ready;
    u8 pad42[0x12];
    ds_ptr owner;} Link;

typedef struct {
    u16 cur;
    u16 prev;
    u16 pressed;
    u16 released;} Buttons;

typedef struct {
    u8 pad0[0x40];
    Link link;
    u8 pad58[0x58];
    Vec pos;
    u8 padbc[0x0e];
    u16 yaw;
    u8 padcc[0xec];
    s32 flags;
    u8 pad1bc[0x412];
    Buttons buttons;
    u8 pad5d6[4];
    u8 mode;
    u8 pad5db[0xc5];
    Vec aim;
    u8 pad6ac[0x0e];
    u8 frozen;
    u8 voice;} Actor;

typedef struct {
    u8 pad0[0x3c];
    s32 running;
    u8 pad40[0x0c];
    ds_ptr player;} World;

static inline s32 sin_idx(s32 idx) {
    return DS_ADDR(data_020f88c4)[idx * 2];
}

static inline s32 cos_idx(s32 idx) {
    return DS_ADDR(data_020f88c4)[idx * 2 + 1];
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline void vec_copy(Vec *dst, Vec *src) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static inline void vec_set(s32 *v, s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

static inline void vec_sub(Vec *out, Vec *a, Vec *b) {
    vec_set((s32 *) out, a->x.v - b->x.v, a->y.v - b->y.v, a->z.v - b->z.v);
}

static inline void press(Buttons *b, u16 bits) {
    b->cur |= bits;
    b->pressed  = b->cur & (b->cur ^ b->prev);
    b->released = b->prev & (b->cur ^ b->prev);
}

static inline void reset_wait(Follower *self, Actor *ctx) {
    Vec *src = &ctx->pos;

    vec_copy(&self->last, src);
    self->wait = 0;
}

static inline u8 *link_owner(Link *link) {
    u8 *p = link->owner;

    if (p != NULL) {
        p -= 4;
    }
    return p;
}

static inline s32 link_active(Link *link) {
    s32 active = 0;

    if (link->on != 0 && link->ready != 0 && link_owner(link) != NULL) {
        active = 1;
    }
    return active;
}

static inline void vec_roty(Vec *v, u16 ang) {
    s32 s = DS_ADDR(data_020f88c4)[(ang >> 4) * 2];
    s32 c = DS_ADDR(data_020f88c4)[(ang >> 4) * 2 + 1];
    s32 x = v->x.v;
    s32 z = v->z.v;
    s64 p;
    s32 nx;
    s32 t;
    p  = (s64) z * s;
    p  = (p + 0x800) >> 12;
    nx = fx_mul(x, c);
    nx += (s32) p;
    p      = (s64) x * s;
    p      = (p + 0x800) >> 12;
    t      = fx_mul(z, c) - (s32) p;
    v->x.v = nx;
    v->z.v = t;
}

static inline PathPoint *cur_point(Follower *self) {
    return (*self->points)[self->nodes[self->cur].idx];
}

/* Update path following for dispatcher mode 2. The follower keeps the path
 * and the actor's last position. Use the player's position and yaw to set
 * a reference position, then update the actor's buttons and heading when
 * the path and proximity checks call for movement.
 */
void func_02029f34(ds_ptr self_va, ds_ptr ctx_va) {
    Follower *self = (self_va != 0u) ? DS_PTR(Follower, self_va) : NULL;
    Actor *ctx = (ctx_va != 0u) ? DS_PTR(Actor, ctx_va) : NULL;
    Vec cp;
    Vec sp;
    Vec d2;
    Vec d1;
    Vec dA;
    Vec dB;
    Vec dC;
    Vec dD;
    Vec t1;
    Vec t2;
    Vec t3;
    Vec off;
    Fx c4;
    s32 dist;
    Fx a;
    Fx b;
    Fx two;
    Fx r;
    Fx r14;
    Fx rf;
    Fx two2;
    Fx rr;
    Fx qz2;
    Fx qx2;
    Fx qz1;
    Fx qx1;
    Fx qzA;
    Fx qxA;
    Fx qzB;
    Fx qxB;
    Fx qzC;
    Fx qxC;
    Fx qzD;
    Fx qxD;
    Angle angA;
    Angle angB;
    Angle ang1;
    Angle angC;
    Angle angD;
    Angle ang1c;
    s32 res;
    s32 can_move;
    s32 can_follow;
    s32 can_reset;
    Vec *pos;
    unsigned short yaw;
    s32 ox;
    s32 oz;
    s32 s;
    s32 c;
    s32 near;
    s32 flag;
    s32 diff;
    s32 type;
    s32 mode;
    s32 sq;
    s32 nx;
    s32 t;

    vec_copy(&self->pos, DS_ADDR(data_0210930c).player->pos);
    func_02007f24(&a, 12.0);
    yaw = DS_GLOBAL(World, data_0210930c).player->yaw;
    ox  = fx_mul(a.v, DS_ADDR(data_020f88c4)[(yaw >> 4) * 2]);
    oz  = fx_mul(a.v, DS_ADDR(data_020f88c4)[(yaw >> 4) * 2 + 1]);
    pos = &ctx->pos;
    func_02007f24(&b, 12.0);
    if (func_0200aef8(pos, &self->pos, b) != 0 &DS_ADDR(data_0210930c).player->frozen == 0) {
        return;
    }

    switch (ctx->mode) {
        case 0:
            break;
        case 1:
            off.x.v = ox;
            off.z.v = oz;
            if (yaw > 0x8000) {
                vec_roty(&off, 0xAAAA);
            } else {
                vec_roty(&off, 0x5555);
            }
            vec_set((s32 *) &t1, self->pos.x.v + off.x.v, self->pos.y.v, self->pos.z.v + off.z.v);
            vec_copy(&self->pos, &t1);
            break;
        case 2:
            off.x.v = ox;
            off.z.v = oz;
            if (yaw > 0x8000) {
                vec_roty(&off, 0x5555);
            } else {
                vec_roty(&off, 0xAAAA);
            }
            vec_set((s32 *) &t2, self->pos.x.v + off.x.v, self->pos.y.v, self->pos.z.v + off.z.v);
            vec_copy(&self->pos, &t2);
            break;
        case 3:
            two.v   = 0x2000;
            two2    = two;
            oz      = fx_mul(oz, two2.v);
            off.x.v = ox;
            off.z.v = oz;
            if (yaw > 0x8000) {
                vec_roty(&off, 0xAAAA);
            } else {
                vec_roty(&off, 0x5555);
            }
            vec_set((s32 *) &t3, self->pos.x.v + off.x.v, self->pos.y.v, self->pos.z.v + off.z.v);
            vec_copy(&self->pos, &t3);
            break;
    }

    if (ctx->link.on != 0) {
        if (!link_active(&ctx->link) && func_0204fa30(&ctx->link) != 5) {
            vec_copy(&ctx->aim, pos);
        }
    }

    if (DS_GLOBAL(World, data_0210930c).running == 0) {
        func_0202b4ec(self, ctx);
        return;
    }
    func_02093534(DS_ADDR(data_0210930c), ctx);
    func_02007f24(&c4, 4.0);
    /* Test proximity in the XZ plane by clearing both heights. */
    dist   = 0;
    cp.x.v = pos->x.v;
    cp.y.v = pos->y.v;
    cp.z.v = pos->z.v;
    cp.y.v = 0;
    sp.x.v = self->pos.x.v;
    sp.y.v = self->pos.y.v;
    sp.z.v = self->pos.z.v;
    sp.y.v = 0;
    res    = func_0200f5d0(&cp, &sp, c4, &dist);
    func_02007f24(&r, 2.0);
    near = 0;
    rr   = r;
    sq   = fx_mul(rr.v, rr.v);
    if (res != 0 && dist < sq) {
        near = 1;
    }

    can_follow = 0;
    if (self->active != 0) {
        r14.v = 0x14000;
        if (func_0200aef8(&self->home, &self->pos, r14) == 0 &DS_ADDR(data_0210930c).player->link.on != 0) {
            can_follow = 1;
        }
    }
    if (can_follow != 0 || self->active == 0) {
        func_0202aca4(self, pos, &self->pos, ctx->flags);
    }
    if (func_02029894(self, ctx) != 0) {
        return;
    }

    if (self->active != 0) {
        can_move = 1;
        flag     = self->arrived;
        if (flag != 0 || (self->arrived == 0 && self->cur >= (u32) (self->count - 1) && *self->nodes[self->cur].info == 1)) {
            /* Compare the bearings from the actor to the current path point
             * and to the reference position. Keep the X subtraction in place
             * to preserve register allocation.
             */
            PathPoint *point = cur_point(self);
            s32 p_z          = pos->z.v;
            s32 s_z          = point->pos.z.v;
            s32 p_y          = pos->y.v;
            s32 s_y          = point->pos.y.v;
            s32 p_x          = pos->x.v;
            s_z -= p_z;
            s_y -= p_y;
            vec_set((s32 *) &d2, point->pos.x.v - p_x, s_y, s_z);
            p_x = self->pos.x.v - p_x;
            vec_set((s32 *) &d1, p_x, self->pos.y.v - p_y, self->pos.z.v - p_z);
            if (flag == 0) {
                qz1    = d1.z;
                qx1    = d1.x;
                ang1.v = func_020985d8(qx1.v, qz1.v);
                ang1c  = ang1;
                qz2    = d2.z;
                qx2    = d2.x;
                diff   = (s16) (u16) ((u16) func_020985d8(qx2.v, qz2.v) - ang1c.v);
                if (diff < 0) {
                    diff = -diff;
                }
                flag = diff >= 0x4000;
            }
            if (flag != 0) {
                can_reset = 1;
                vec_copy(&self->target, &self->pos);
                if (res == 0) {
                    vec_set((s32 *) &dA, self->target.x.v - pos->x.v, self->target.y.v - pos->y.v,
                            self->target.z.v - pos->z.v);
                    qzA    = dA.z;
                    qxA    = dA.x;
                    angA.v = func_020985d8(qxA.v, qzA.v);
                    if (func_020299a0(self, ctx, angA) == 0) {
                        press(&ctx->buttons, 0x40);
                        func_0204a5f8(&ctx->buttons, &angA);
                        can_reset = 0;
                    }
                } else if (near != 0) {
                    vec_set((s32 *) &dB, pos->x.v - self->target.x.v, pos->y.v - self->target.y.v,
                            pos->z.v - self->target.z.v);
                    qzB    = dB.z;
                    qxB    = dB.x;
                    angB.v = func_020985d8(qxB.v, qzB.v);
                    if (func_020299a0(self, ctx, angB) == 0) {
                        press(&ctx->buttons, 0x40);
                        func_0204a5f8(&ctx->buttons, &angB);
                        can_reset = 0;
                    }
                }
                if (can_reset == 0) {
                    return;
                }
                reset_wait(self, ctx);
                return;
            }
        }

        if (self->arrived == 0) {
            if (func_0202adf8(self, pos) == 0) {
                self->arrived = 1;
            }
            if (self->triggered == 0) {
                type = *self->nodes[self->cur].info & ~1;
                if (type & 0x40) {
                    can_move = 0;
                } else if (type != 0) {
                    if (type & ctx->flags) {
                        if (func_020296a4(self, ctx, type & ctx->flags) != 0) {
                            self->triggered = 1;
                        } else {
                            can_move = 0;
                        }
                    } else {
                        can_move = 0;
                        if (func_02086204(DS_ADDR(data_02104d90), 10) != 0) {
                            mode = ctx->mode;
                            if (mode < 4) {
                                func_02092b68(DS_ADDR(data_0210930c), mode, func_02086f44(DS_ADDR(data_02104d90), ctx->voice));
                            }
                        }
                    }
                } else {
                    self->triggered = 1;
                }
            }
        }
        if (self->arrived != 0) {
            return;
        }
        if (can_move != 0) {
            vec_copy(&self->target, &cur_point(self)->pos);
        }
        if (can_move != 0) {
            if (res != 0) {
                self->arrived = 1;
            }
            vec_set((s32 *) &dC, self->target.x.v - pos->x.v, self->target.y.v - pos->y.v, self->target.z.v - pos->z.v);
            press(&ctx->buttons, 0x40);
            qzC    = dC.z;
            qxC    = dC.x;
            angC.v = func_020985d8(qxC.v, qzC.v);
            func_0204a5f8(&ctx->buttons, &angC);
            return;
        }
        reset_wait(self, ctx);
        return;
    }

    vec_copy(&self->target, &self->pos);
    rf.v = 0xF000;
    if (func_0200aef8(pos, &self->pos, rf) == 0) {
        vec_set((s32 *) &dD, self->target.x.v - pos->x.v, self->target.y.v - pos->y.v, self->target.z.v - pos->z.v);
        press(&ctx->buttons, 0x40);
        qzD    = dD.z;
        qxD    = dD.x;
        angD.v = func_020985d8(qxD.v, qzD.v);
        func_0204a5f8(&ctx->buttons, &angD);
        return;
    }
    reset_wait(self, ctx);
}
