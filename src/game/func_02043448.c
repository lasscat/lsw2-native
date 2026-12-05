/* Converted from lsw2-cpp (func_02043448) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Fx {
    s32 v;
} Fx;

typedef struct UnkFlags {
    u16 f0 : 1;
    u16 f1 : 1;
    u16 rest : 14;
} UnkFlags;

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Vec3Pair {
    Vec3 a;
    Vec3 b;
} Vec3Pair;

typedef struct AnimRef {
    s32 cur;
    s32 f4;
    ds_ptr data;
} AnimRef;

typedef struct Node {
    u8 pad0[0x34];
    Vec3 pos;
    u8 pad40[0x15];
    u8 moved;
} Node;

typedef struct Entity {
    ds_ptr vtbl;
    u8 pad04[0x3c];
    u8 f40;
    u8 pad41[0x6f];
    Vec3 pos;      /* 0xb0 */
    u8 padbc[0xe];
    u16 yaw;       /* 0xca */
    u8 padcc[5];
    u8 moved;      /* 0xd1 */
    u8 padd2[2];
    u8 anim[0x74]; /* 0xd4 */
    ds_ptr f148;   /* 0x148 */
    u8 pad14c[2];
    UnkFlags f14e; /* 0x14e */
    u8 pad150[0x32];
    u16 kind;      /* 0x182 */
    u8 pad184[0x44e];
    u16 f5d2;      /* 0x5d2 */
    u8 pad5d4[0xc];
    u8 f5e0[4];    /* 0x5e0 */
} Entity;

typedef struct GrabState {
    s32 state;
    u8 f04[8];
    ds_ptr owner;
    ds_ptr ent;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    Node node;
} GrabState;

typedef struct Self {
    u8 pad0[4];
    ds_ptr owner;
    u8 pad8[4];
    u8 flags;
    u8 padd[3];
    ds_ptr st;
} Self;

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline Vec3 vec_add(Vec3 a, Vec3 b) {
    Vec3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline Vec3 vec_sub(Vec3 a, Vec3 b) {
    Vec3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

static inline Vec3 vec_scale(Vec3 v, s32 s) {
    Vec3 r;
    r.x = fx_mul(v.x, s);
    r.y = fx_mul(v.y, s);
    r.z = fx_mul(v.z, s);
    return r;
}

static inline s32 sqrt_half(s64 sq) {
    DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)(sq << 2));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
    }
    return ((s32)DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
}

static inline s32 vec_length(Vec3 v) {
    s64 sq = (s64)v.x * v.x;
    sq += (s64)v.y * v.y;
    sq += (s64)v.z * v.z;
    return sqrt_half(sq);
}

static inline bool vec_ne(Vec3 a, Vec3 b) {
    return a.x != b.x || a.y != b.y || a.z != b.z;
}

static inline void move_to(Vec3 *pos, u8 *moved, const Vec3 *v) {
    if (vec_ne(*pos, *v)) {
        *pos = *v;
        *moved = 1u;
    }
}

static inline s32 anim_cur(Entity *e) {
    return e->f148 != 0u ? DS_PTR(AnimRef, e->f148)->cur : 0;
}

static inline s32 anim_len(Entity *e) {
    if (e->f148 != 0u) {
        ds_ptr data_va = DS_PTR(AnimRef, e->f148)->data;
        return (s32)DS_FIELD_R(u16, data_va, 4u) << 12;
    }
    return 0;
}

static inline u16 ds_get_ang(ds_ptr a_va, ds_ptr b_va) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(4u);
    u16 res;
    func_020290e0(out_va, (s32)a_va, (s32)b_va);
    res = DS_FIELD_R(u16, out_va, 0u);
    ds_stack_restore(sp_mark);
    return res;
}

static inline s32 ds_ent_dist(ds_ptr a_va, ds_ptr b_va) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(4u);
    s32 res;
    func_02029324(out_va, (s32)a_va, (s32)b_va, 0);
    res = DS_FIELD_R(s32, out_va, 0u);
    ds_stack_restore(sp_mark);
    return res;
}

static inline Vec3 ds_vec_norm(Vec3 in) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr in_va = ds_stack_alloc(12u);
    ds_ptr out_va = ds_stack_alloc(12u);
    Vec3 res;
    *DS_PTR(Vec3, in_va) = in;
    func_0200ad80(out_va, in_va);
    res = *DS_PTR(Vec3, out_va);
    ds_stack_restore(sp_mark);
    return res;
}

static inline Vec3 ds_vec_flat(Vec3 in, s32 y) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr in_va = ds_stack_alloc(12u);
    ds_ptr out_va = ds_stack_alloc(12u);
    Vec3 res;
    *DS_PTR(Vec3, in_va) = in;
    func_0200d6d0((s32)out_va, (s32)in_va, y);
    res = *DS_PTR(Vec3, out_va);
    ds_stack_restore(sp_mark);
    return res;
}

static inline Vec3 ds_ent_top_pos(ds_ptr e_va) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(12u);
    Vec3 res;
    func_02029398(out_va, e_va);
    res = *DS_PTR(Vec3, out_va);
    ds_stack_restore(sp_mark);
    return res;
}

static inline s32 ds_ent_height(ds_ptr e_va) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(4u);
    s32 res;
    func_020293f8(out_va, e_va);
    res = DS_FIELD_R(s32, out_va, 0u);
    ds_stack_restore(sp_mark);
    return res;
}

static inline u16 abs_ang(u16 x) {
    if ((s16)x < 0) {
        return (u16)(-(s16)x);
    }
    return x;
}

static inline bool facing(ds_ptr a_va, ds_ptr b_va) {
    if (a_va == 0u || b_va == 0u) {
        return false;
    }
    return abs_ang((u16)(ds_get_ang(a_va, b_va) - DS_PTR(Entity, a_va)->yaw)) < 0x1555u;
}

static inline bool in_range(ds_ptr a_va, ds_ptr b_va) {
    Entity *a = DS_PTR(Entity, a_va);
    Entity *b = DS_PTR(Entity, b_va);
    s32 len = vec_length(vec_sub(a->pos, b->pos));
    return len >= 0x6c00 && len <= 0x8c00;
}

static inline Vec3 delta_pos(Entity *a, Entity *b) {
    Vec3 r;
    r.x = b->pos.x - a->pos.x;
    r.y = b->pos.y - a->pos.y;
    r.z = b->pos.z - a->pos.z;
    return r;
}

static inline Vec3Pair place(ds_ptr a_va, ds_ptr b_va) {
    Entity *a = DS_PTR(Entity, a_va);
    Entity *b = DS_PTR(Entity, b_va);
    Vec3 d = delta_pos(a, b);
    s32 len = vec_length(d) - 0x7c00;
    Vec3 s = vec_scale(ds_vec_norm(d), len >> 1);
    Vec3Pair p;
    p.a = vec_add(a->pos, s);
    p.b = vec_sub(b->pos, s);
    return p;
}

static inline bool can_place(ds_ptr a_va, ds_ptr b_va) {
    Vec3Pair p = place(a_va, b_va);
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr pa_va = ds_stack_alloc(12u);
    ds_ptr pb_va = ds_stack_alloc(12u);
    bool ok;
    *DS_PTR(Vec3, pa_va) = p.a;
    *DS_PTR(Vec3, pb_va) = p.b;
    ok = func_02042fa8(a_va, pa_va) == 0 && func_02042fa8(b_va, pb_va) == 0;
    ds_stack_restore(sp_mark);
    return ok;
}

static inline void start_grabbed(ds_ptr e_va) {
    if (e_va != 0u) {
        Entity *e = DS_PTR(Entity, e_va);
        s32 len;
        DS_VCALL(e_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), e_va, 0x75, 0, 1, 0);
        len = anim_len(e);
        func_0209f948(e_va + 0xd4u, len >> 1);
        e->f14e.f0 = 0u;
    }
}

static inline bool is_grab_kind(Entity *e) {
    switch (e->kind) {
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
            return true;
        default:
            return false;
    }
}

static inline bool any_grabbed(ds_ptr a_va, ds_ptr b_va) {
    return a_va != 0u && b_va != 0u &&
           (is_grab_kind(DS_PTR(Entity, a_va)) || is_grab_kind(DS_PTR(Entity, b_va)));
}

static inline bool can_release(ds_ptr e_va) {
    Entity *e;
    if (e_va == 0u) {
        return true;
    }
    e = DS_PTR(Entity, e_va);
    switch (e->kind) {
        case 0x74:
        case 0x75:
            return false;
        case 0x76:
        case 0x77:
            return e->f14e.f1 == 1u;
        default:
            return true;
    }
}

static inline void sync_anim(ds_ptr a_va, ds_ptr b_va, s32 lim) {
    if (a_va != 0u && b_va != 0u) {
        Entity *a = DS_PTR(Entity, a_va);
        s32 cur = anim_cur(a);
        if (cur < lim) {
            DS_VCALL(a_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), a_va, 0x76, 0, 1, 0);
            DS_VCALL(b_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), b_va, 0x77, 0, 1, 0);
        } else {
            s32 len;
            func_0209f948(a_va + 0xd4u, cur - lim);
            len = anim_len(a);
            func_0209f948(b_va + 0xd4u, len - anim_cur(a) - 0x1000);
        }
    }
}

static inline Vec3 top_of(ds_ptr e_va) {
    Vec3 zero = {0, 0, 0};
    return vec_add(ds_ent_top_pos(e_va), ds_vec_flat(zero, ds_ent_height(e_va) >> 1));
}

static inline void follow(ds_ptr n_va, ds_ptr a_va, ds_ptr b_va) {
    if (n_va != 0u) {
        Node *n = DS_PTR(Node, n_va);
        Vec3 ta = top_of(a_va);
        Vec3 tb = top_of(b_va);
        Vec3 m;
        m.x = (ta.x + tb.x) >> 1;
        m.y = (ta.y + tb.y) >> 1;
        m.z = (ta.z + tb.z) >> 1;
        move_to(&n->pos, &n->moved, &m);
        func_020bc4cc(n_va + 0x10u, 1);
    }
}

static inline bool wants_close(GrabState *st, ds_ptr player_va) {
    if ((DS_FIELD_R(u8, st->owner, 0xcu) & 2u) == 0u) {
        return false;
    }
    return func_02028068(st->ent, player_va) != 0;
}

static inline ds_ptr get_player(void) {
    return DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu);
}

static inline void begin_grab(GrabState *st, ds_ptr a_va, ds_ptr b_va) {
    if (a_va != 0u && b_va != 0u) {
        Entity *a = DS_PTR(Entity, a_va);
        Entity *b = DS_PTR(Entity, b_va);
        Vec3Pair pair = place(a_va, b_va);
        move_to(&a->pos, &a->moved, &pair.a);
        move_to(&b->pos, &b->moved, &pair.b);
        func_0202915c((s32)a_va, (s32)b_va);
        func_0202915c((s32)b_va, (s32)a_va);
        func_020049cc(a_va, 0);
        func_020049cc(b_va, 0);
        DS_VCALL(a_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), a_va, 0, 0, 1, 0);
        DS_VCALL(b_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), b_va, 0, 0, 1, 0);
        DS_VCALL(a_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), a_va, 0x74, 0, 1, 0);
        start_grabbed(b_va);
        func_02029428((s32)a_va);
        func_02029428((s32)b_va);
    }
    st->state = 2;
}

ds_ptr func_02043448(ds_ptr self_va) {
    Self *self = DS_PTR(Self, self_va);
    ds_ptr st_va = self->st;
    GrabState *st = DS_PTR(GrabState, st_va);
    ds_ptr player_va = get_player();
    ds_ptr a_va;
    ds_ptr b_va;
    bool ok;

    func_02027ffc(st_va + 4u);
    st->f1c += 0x1e000;
    st->f18 = func_02043148(player_va) != 0 ? st->f18 + 0x6000 : 0;
    if (func_02043118((s32)DS_PTR(Entity, st->ent)->kind) != 0) {
        st->f1c = 0;
    }
    {
        bool go = false;
        if (wants_close(st, player_va) && st->state != 5) {
            go = true;
        }
        if (go) {
            func_0202817c(st->ent, player_va);
            st->state = 5;
            st->f20 = 45;
        }
    }

    switch (st->state) {
        case 0:
            a_va = st->ent;
            b_va = get_player();
            ok = a_va != 0u && b_va != 0u && func_0204317c(a_va) != 0 &&
                 func_0204317c(b_va) != 0 && facing(a_va, b_va) &&
                 in_range(a_va, b_va) && can_place(a_va, b_va);
            if (ok && func_0202925c(st->f18) != 0) {
                a_va = st->ent;
                b_va = get_player();
                begin_grab(st, a_va, b_va);
            } else {
                player_va = get_player();
                if (ds_ent_dist(st->ent, player_va) <= 0x8000) {
                    st->state = 1;
                } else if (func_0202925c(st->f1c) != 0) {
                    ds_ptr o_va;
                    func_020291d4(st->ent, 1u);
                    o_va = func_0205e80c(0x1cu, 1u, 4);
                    if (o_va != 0u) {
                        func_020385cc(o_va, st->ent, (s32)get_player());
                    }
                    func_0202c1a8((s32)(st->ent + 0x5e0u), (s32)o_va);
                    st->state = 4;
                } else {
                    u16 dir = ds_get_ang(st->ent, get_player());
                    if (func_0204301c(st->ent + 0xb0u, dir, 0x1000) == 0) {
                        func_0202921c(st->ent, dir);
                    }
                }
            }
            break;
        case 1:
            a_va = st->ent;
            b_va = get_player();
            ok = a_va != 0u && b_va != 0u && func_0204317c(a_va) != 0 &&
                 func_0204317c(b_va) != 0 && facing(a_va, b_va) &&
                 in_range(a_va, b_va) && can_place(a_va, b_va);
            if (ok && func_0202925c(st->f18) != 0) {
                a_va = st->ent;
                b_va = get_player();
                begin_grab(st, a_va, b_va);
            } else {
                player_va = get_player();
                if (ds_ent_dist(st->ent, player_va) > 0x8000) {
                    st->state = 0;
                } else {
                    Entity *ent = DS_PTR(Entity, st->ent);
                    if (ent->kind == 0x23u && ent->f14e.f1 == 1u) {
                        st->state = 3;
                        st->f20 = (s32)func_02062ae4(0x18);
                    } else {
                        func_0202915c((s32)st->ent, (s32)get_player());
                        func_02028010((s32)(st_va + 4u), (s32)st->ent, 0x800);
                    }
                }
            }
            break;
        case 2:
            if (func_02043148(get_player()) != 0) {
                a_va = st->ent;
                b_va = get_player();
                if (any_grabbed(a_va, b_va)) {
                    if (a_va != 0u && b_va != 0u) {
                        Entity *a = DS_PTR(Entity, a_va);
                        Entity *b = DS_PTR(Entity, b_va);
                        if (a->kind == 0x74u) {
                            if (a->f14e.f1 == 1u) {
                                start_grabbed(a_va);
                            }
                        } else if (a->kind == 0x75u && b->kind == 0x75u) {
                            if ((b->f5d2 & 0x800u) != 0u) {
                                sync_anim(b_va, a_va, 0x800);
                            } else {
                                sync_anim(a_va, b_va, 0x147);
                            }
                            if (func_02062b3c(2u) != 0) {
                                follow(st_va + 0x24u, a_va, b_va);
                            }
                        } else {
                            if (can_release(a_va)) {
                                func_02029468((s32)a_va);
                            }
                            if (can_release(b_va)) {
                                func_02029468((s32)b_va);
                            }
                        }
                    }
                    break;
                }
            }
            st->f18 = 0;
            st->f1c = 0;
            st->state = 0;
            break;
        case 3:
            if (st->f20 <= 0) {
                st->state = 0;
            }
            st->f20--;
            break;
        case 4:
            b_va = get_player();
            if (b_va != 0u) {
                func_0202915c((s32)st->ent, (s32)b_va);
                switch (DS_PTR(Entity, b_va)->kind) {
                    case 0x17:
                        func_020291d4(st->ent, 1u);
                        break;
                    case 0x4a:
                        break;
                    default:
                        if ((DS_FIELD_R(u8, st->owner, 0xcu) & 2u) != 0u) {
                            st->f1c = 0;
                            st->state = 0;
                        }
                        break;
                }
            }
            break;
        case 5:
            if (--st->f20 > 0) {
                func_020281dc(st->ent, get_player());
            }
            player_va = get_player();
            if (DS_PTR(Entity, player_va)->f40 != 0u) {
                func_02029468((s32)player_va);
                st->state = 0;
            }
            break;
        case 6:
            if (--st->f20 <= 0) {
                DS_VCALL(st->ent, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), st->ent, 0, 1, 1, 0);
                st->state = 0;
            }
            break;
    }
    if ((self->flags & 2u) != 0u) {
        func_0204a62c(self->owner + 0x5ceu, self->owner);
    }
    return self_va;
}
