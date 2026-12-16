/* Converted from lsw2-cpp (func_02029f34) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 v;
} Fx;

typedef struct {
    u16 v;
} Angle;

typedef struct {
    Fx x;
    Fx y;
    Fx z;
} Vec;

typedef struct {
    u8 pad0[0x14];
    Vec pos;
} PathPoint;

typedef struct {
    u8 idx;
    ds_ptr info;
} PathNode;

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
    u8 wait;
} Follower;

typedef struct {
    u8 on;
    u8 ready;
    u8 pad42[0x12];
    ds_ptr owner;
} Link;

typedef struct {
    u16 cur;
    u16 prev;
    u16 pressed;
    u16 released;
} Buttons;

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
    u8 voice;
} Actor;

typedef struct {
    u8 pad0[0x3c];
    s32 running;
    u8 pad40[0x0c];
    ds_ptr player;
} World;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline void vec_copy(Vec *dst, const Vec *src) {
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

static inline void press(Buttons *b, u16 bits) {
    b->cur |= bits;
    b->pressed  = b->cur & (b->cur ^ b->prev);
    b->released = b->prev & (b->cur ^ b->prev);
}

static inline void reset_wait(Follower *self, Actor *ctx) {
    vec_copy(&self->last, &ctx->pos);
    self->wait = 0;
}

static inline ds_ptr link_owner(const Link *link) {
    ds_ptr p = link->owner;
    if (p != 0u) {
        p -= 4u;
    }
    return p;
}

static inline s32 link_active(const Link *link) {
    s32 active = 0;
    if (link->on != 0 && link->ready != 0 && link_owner(link) != 0u) {
        active = 1;
    }
    return active;
}

static inline void vec_roty(Vec *v, u16 ang) {
    const s16 *sincos = DS_PTR(const s16, DS_ADDR(data_020f88c4));
    s32 s = sincos[(ang >> 4) * 2];
    s32 c = sincos[(ang >> 4) * 2 + 1];
    s32 x = v->x.v;
    s32 z = v->z.v;
    s64 p;
    s32 nx;
    s32 t;
    p      = (s64)z * s;
    p      = (p + 0x800) >> 12;
    nx     = fx_mul(x, c);
    nx    += (s32)p;
    p      = (s64)x * s;
    p      = (p + 0x800) >> 12;
    t      = fx_mul(z, c) - (s32)p;
    v->x.v = nx;
    v->z.v = t;
}

static inline const PathPoint *cur_point(const Follower *self) {
    ds_ptr arr_va = *DS_PTR(ds_ptr, self->points);
    ds_ptr pt_va = DS_PTR(ds_ptr, arr_va)[self->nodes[self->cur].idx];
    return DS_PTR(const PathPoint, pt_va);
}

/* Update path following for dispatcher mode 2. The follower keeps the path
 * and the actor's last position. Use the player's position and yaw to set
 * a reference position, then update the actor's buttons and heading when
 * the path and proximity checks call for movement.
 */
void func_02029f34(ds_ptr self_va, ds_ptr ctx_va) {
    Follower *self = (self_va != 0u) ? DS_PTR(Follower, self_va) : NULL;
    Actor *ctx = (ctx_va != 0u) ? DS_PTR(Actor, ctx_va) : NULL;
    ds_ptr player_va = DS_GLOBAL(World, data_0210930c).player;
    Actor *player = DS_PTR(Actor, player_va);
    const s16 *sincos = DS_PTR(const s16, DS_ADDR(data_020f88c4));
    ds_ptr mark = ds_stack_mark();
    ds_ptr fx_va = ds_stack_alloc(4u);
    ds_ptr cp_va = ds_stack_alloc((u32)sizeof(Vec));
    ds_ptr sp_va = ds_stack_alloc((u32)sizeof(Vec));
    ds_ptr dist_va = ds_stack_alloc(4u);
    ds_ptr ang_va = ds_stack_alloc(4u);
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
    Fx a;
    Fx b;
    Fx c4;
    Fx r;
    Fx r14;
    Fx rf;
    Fx two;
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
    ds_ptr pos_va = ctx_va + 0xb0u;
    ds_ptr self_pos_va = self_va + 0x70u;
    ds_ptr buttons_va = ctx_va + 0x5ceu;
    u16 yaw;
    s32 ox;
    s32 oz;
    s32 near;
    s32 flag;
    s32 diff;
    s32 type;
    s32 mode;
    s32 sq;

    vec_copy(&self->pos, &player->pos);
    func_02007f24(fx_va, 12.0);
    a.v = *DS_PTR(s32, fx_va);
    yaw = player->yaw;
    ox  = fx_mul(a.v, sincos[(yaw >> 4) * 2]);
    oz  = fx_mul(a.v, sincos[(yaw >> 4) * 2 + 1]);
    pos = &ctx->pos;
    func_02007f24(fx_va, 12.0);
    b.v = *DS_PTR(s32, fx_va);
    if (func_0200aef8(pos_va, self_pos_va, b.v) != 0 && player->frozen == 0) {
        ds_stack_restore(mark);
        return;
    }

    switch (ctx->mode) {
        case 0:
            break;
        case 1:
            off.x.v = ox;
            off.z.v = oz;
            if (yaw > 0x8000u) {
                vec_roty(&off, 0xAAAAu);
            } else {
                vec_roty(&off, 0x5555u);
            }
            vec_set((s32 *)&t1, self->pos.x.v + off.x.v, self->pos.y.v, self->pos.z.v + off.z.v);
            vec_copy(&self->pos, &t1);
            break;
        case 2:
            off.x.v = ox;
            off.z.v = oz;
            if (yaw > 0x8000u) {
                vec_roty(&off, 0x5555u);
            } else {
                vec_roty(&off, 0xAAAAu);
            }
            vec_set((s32 *)&t2, self->pos.x.v + off.x.v, self->pos.y.v, self->pos.z.v + off.z.v);
            vec_copy(&self->pos, &t2);
            break;
        case 3:
            two.v   = 0x2000;
            two2    = two;
            oz      = fx_mul(oz, two2.v);
            off.x.v = ox;
            off.z.v = oz;
            if (yaw > 0x8000u) {
                vec_roty(&off, 0xAAAAu);
            } else {
                vec_roty(&off, 0x5555u);
            }
            vec_set((s32 *)&t3, self->pos.x.v + off.x.v, self->pos.y.v, self->pos.z.v + off.z.v);
            vec_copy(&self->pos, &t3);
            break;
    }

    if (ctx->link.on != 0) {
        if (!link_active(&ctx->link) && func_0204fa30(ctx_va + 0x40u) != 5u) {
            vec_copy(&ctx->aim, pos);
        }
    }

    if (DS_GLOBAL(World, data_0210930c).running == 0) {
        func_0202b4ec(self_va, ctx_va);
        ds_stack_restore(mark);
        return;
    }
    func_02093534((s32)DS_ADDR(data_0210930c), (s32)ctx_va);
    func_02007f24(fx_va, 4.0);
    c4.v = *DS_PTR(s32, fx_va);
    /* Test proximity in the XZ plane by clearing both heights. */
    *DS_PTR(s32, dist_va) = 0;
    {
        Vec *cp = DS_PTR(Vec, cp_va);
        Vec *sp = DS_PTR(Vec, sp_va);
        cp->x.v = pos->x.v;
        cp->y.v = 0;
        cp->z.v = pos->z.v;
        sp->x.v = self->pos.x.v;
        sp->y.v = 0;
        sp->z.v = self->pos.z.v;
    }
    res = func_0200f5d0(cp_va, sp_va, c4.v, dist_va);
    func_02007f24(fx_va, 2.0);
    r.v  = *DS_PTR(s32, fx_va);
    near = 0;
    rr   = r;
    sq   = fx_mul(rr.v, rr.v);
    if (res != 0 && *DS_PTR(s32, dist_va) < sq) {
        near = 1;
    }

    can_follow = 0;
    if (self->active != 0) {
        r14.v = 0x14000;
        if (func_0200aef8(self_va + 0x58u, self_pos_va, r14.v) == 0 && player->link.on != 0) {
            can_follow = 1;
        }
    }
    if (can_follow != 0 || self->active == 0) {
        func_0202aca4(self_va, (s32)pos_va, self_pos_va, ctx->flags);
    }
    if (func_02029894(self_va, ctx_va) != 0) {
        ds_stack_restore(mark);
        return;
    }

    if (self->active != 0) {
        can_move = 1;
        flag     = self->arrived;
        if (flag != 0 || (self->arrived == 0 && (u32)self->cur >= (u32)(self->count - 1) &&
                          *DS_PTR(u8, self->nodes[self->cur].info) == 1u)) {
            /* Compare the bearings from the actor to the current path point
             * and to the reference position. Keep the X subtraction in place
             * to preserve register allocation.
             */
            const PathPoint *point = cur_point(self);
            s32 p_z = pos->z.v;
            s32 s_z = point->pos.z.v;
            s32 p_y = pos->y.v;
            s32 s_y = point->pos.y.v;
            s32 p_x = pos->x.v;
            s_z -= p_z;
            s_y -= p_y;
            vec_set((s32 *)&d2, point->pos.x.v - p_x, s_y, s_z);
            p_x = self->pos.x.v - p_x;
            vec_set((s32 *)&d1, p_x, self->pos.y.v - p_y, self->pos.z.v - p_z);
            if (flag == 0) {
                qz1    = d1.z;
                qx1    = d1.x;
                ang1.v = (u16)func_020985d8(qx1.v, qz1.v);
                ang1c  = ang1;
                qz2    = d2.z;
                qx2    = d2.x;
                diff   = (s16)(u16)((u16)func_020985d8(qx2.v, qz2.v) - ang1c.v);
                if (diff < 0) {
                    diff = -diff;
                }
                flag = diff >= 0x4000;
            }
            if (flag != 0) {
                can_reset = 1;
                vec_copy(&self->target, &self->pos);
                if (res == 0) {
                    vec_set((s32 *)&dA, self->target.x.v - pos->x.v, self->target.y.v - pos->y.v,
                            self->target.z.v - pos->z.v);
                    qzA    = dA.z;
                    qxA    = dA.x;
                    angA.v = (u16)func_020985d8(qxA.v, qzA.v);
                    if (func_020299a0(self_va, ctx_va, angA.v) == 0) {
                        press(&ctx->buttons, 0x40u);
                        *DS_PTR(u16, ang_va) = angA.v;
                        func_0204a5f8(buttons_va, ang_va);
                        can_reset = 0;
                    }
                } else if (near != 0) {
                    vec_set((s32 *)&dB, pos->x.v - self->target.x.v, pos->y.v - self->target.y.v,
                            pos->z.v - self->target.z.v);
                    qzB    = dB.z;
                    qxB    = dB.x;
                    angB.v = (u16)func_020985d8(qxB.v, qzB.v);
                    if (func_020299a0(self_va, ctx_va, angB.v) == 0) {
                        press(&ctx->buttons, 0x40u);
                        *DS_PTR(u16, ang_va) = angB.v;
                        func_0204a5f8(buttons_va, ang_va);
                        can_reset = 0;
                    }
                }
                if (can_reset == 0) {
                    ds_stack_restore(mark);
                    return;
                }
                reset_wait(self, ctx);
                ds_stack_restore(mark);
                return;
            }
        }

        if (self->arrived == 0) {
            if (func_0202adf8(self_va, (s32)pos_va) == 0) {
                self->arrived = 1;
            }
            if (self->triggered == 0) {
                type = (s32)(*DS_PTR(u8, self->nodes[self->cur].info) & ~1u);
                if ((type & 0x40) != 0) {
                    can_move = 0;
                } else if (type != 0) {
                    if ((type & ctx->flags) != 0) {
                        if (func_020296a4(self_va, ctx_va, (u32)(type & ctx->flags)) != 0) {
                            self->triggered = 1;
                        } else {
                            can_move = 0;
                        }
                    } else {
                        can_move = 0;
                        if (game_save_has_flag((s32)DS_ADDR(data_02104d90), 10) != 0) {
                            mode = ctx->mode;
                            if (mode < 4) {
                                game_party_queue_slot_selector((s32)DS_ADDR(data_0210930c), mode,
                                              (s8)func_02086f44((s32)DS_ADDR(data_02104d90), ctx->voice));
                            }
                        }
                    }
                } else {
                    self->triggered = 1;
                }
            }
        }
        if (self->arrived != 0) {
            ds_stack_restore(mark);
            return;
        }
        if (can_move != 0) {
            vec_copy(&self->target, &cur_point(self)->pos);
        }
        if (can_move != 0) {
            if (res != 0) {
                self->arrived = 1;
            }
            vec_set((s32 *)&dC, self->target.x.v - pos->x.v, self->target.y.v - pos->y.v,
                    self->target.z.v - pos->z.v);
            press(&ctx->buttons, 0x40u);
            qzC    = dC.z;
            qxC    = dC.x;
            angC.v = (u16)func_020985d8(qxC.v, qzC.v);
            *DS_PTR(u16, ang_va) = angC.v;
            func_0204a5f8(buttons_va, ang_va);
            ds_stack_restore(mark);
            return;
        }
        reset_wait(self, ctx);
        ds_stack_restore(mark);
        return;
    }

    vec_copy(&self->target, &self->pos);
    rf.v = 0xF000;
    if (func_0200aef8(pos_va, self_pos_va, rf.v) == 0) {
        vec_set((s32 *)&dD, self->target.x.v - pos->x.v, self->target.y.v - pos->y.v,
                self->target.z.v - pos->z.v);
        press(&ctx->buttons, 0x40u);
        qzD    = dD.z;
        qxD    = dD.x;
        angD.v = (u16)func_020985d8(qxD.v, qzD.v);
        *DS_PTR(u16, ang_va) = angD.v;
        func_0204a5f8(buttons_va, ang_va);
        ds_stack_restore(mark);
        return;
    }
    reset_wait(self, ctx);
    ds_stack_restore(mark);
}
