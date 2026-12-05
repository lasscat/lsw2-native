/* Converted from lsw2-cpp (func_02042008) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Value types lowered from the original C++ classes to plain C11 structs. */
typedef struct Fx { s32 v; } Fx;
typedef struct Vec3 { Fx x; Fx y; Fx z; } Vec3;
typedef struct { s16 v; } Ang;
typedef struct Hit { s32 a; s32 b; } Hit;

/* Actor / State / Ctrl byte offsets (frozen ARM):
 * Actor: pos 0xb0, yaw 0xca, yawDirty 0xd0, posDirty 0xd1,
 *        bits 0x14e, anim 0x182, zone 0x6b0 (Zone: vptr@0, pos@4, radius2@0x10).
 * State: state 0x00, owner 0x04, actor 0x08, pos 0x0c, timer 0x18,
 *        parts 0x1c, charge 0x24, node 0x28.
 * Ctrl:  vtbl 0x00, parent 0x04, flags 0x0c, st 0x10.
 */

static void vec_init(Vec3 *r, s32 x, s32 y, s32 z) {
    r->x.v = x;
    r->y.v = y;
    r->z.v = z;
}

static s32 vec_ne(const Vec3 *a, const Vec3 *b) {
    return !(a->x.v == b->x.v && a->y.v == b->y.v && a->z.v == b->z.v);
}

static void vec_sub(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z.v - b->z.v;
    s32 y  = a->y.v - b->y.v;
    s32 x  = a->x.v - b->x.v;
    r->x.v = x;
    r->y.v = y;
    r->z.v = z;
}

static void vec_add(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    r->z.v = a->z.v + b->z.v;
    r->y.v = a->y.v + b->y.v;
    r->x.v = a->x.v + b->x.v;
}

static Ang fx_atan2(Fx x, Fx z) {
    Ang r;
    r.v = (s16) func_020985d8(x.v, z.v);
    return r;
}

static Ang vec_yaw(const Vec3 *v) {
    return fx_atan2(v->x, v->z);
}

static s32 vec_y(const Vec3 *v) {
    return v->y.v;
}

static void actor_call(ds_ptr a, s32 id, s32 b, s32 c) {
    DS_VCALL(a, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), a, id, b, c, 0);
}

static void actor_set_yaw(ds_ptr a, Ang yaw) {
    if (DS_FIELD_R(u16, a, 0xcau) != (u16) yaw.v) {
        DS_FIELD_W(u16, a, 0xcau, (u16) yaw.v);
        DS_FIELD_W(u8, a, 0xd0u, 1);
    }
}

static void actor_set_pos(ds_ptr a, const Vec3 *p) {
    Vec3 cur;
    cur.x.v = DS_FIELD_R(s32, a, 0xb0u);
    cur.y.v = DS_FIELD_R(s32, a, 0xb4u);
    cur.z.v = DS_FIELD_R(s32, a, 0xb8u);
    if (vec_ne(&cur, p)) {
        DS_FIELD_W(s32, a, 0xb0u, p->x.v);
        DS_FIELD_W(s32, a, 0xb4u, p->y.v);
        DS_FIELD_W(s32, a, 0xb8u, p->z.v);
        DS_FIELD_W(u8, a, 0xd1u, 1);
    }
}

static void actor_set_pos_xyz(ds_ptr a, s32 x, s32 y, s32 z) {
    Vec3 v;
    vec_init(&v, x, y, z);
    actor_set_pos(a, &v);
}

static void actor_step(ds_ptr b, const Vec3 *p, const Vec3 *n) {
    s32 spd = DS_FIELD_R(s32, DS_ADDR(data_020fe208), 8);
    Vec3 v;
    vec_init(&v,
             p->x.v + (s32) (((s64) n->x.v * spd + 0x800) >> 12),
             p->y.v + (s32) (((s64) n->y.v * spd + 0x800) >> 12),
             p->z.v + (s32) (((s64) n->z.v * spd + 0x800) >> 12));
    actor_set_pos(b, &v);
}

static s32 can_see_player(ds_ptr st_va) {
    s32 seen        = 0;
    ds_ptr actor    = DS_FIELD_R(ds_ptr, st_va, 0x08u);
    ds_ptr game_va  = DS_ADDR(data_0210930c);
    ds_ptr player   = DS_FIELD_R(ds_ptr, game_va, 0x4cu);
    ds_ptr world    = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, game_va, 0x68u), 0x384u);
    ds_ptr mark     = ds_stack_mark();
    ds_ptr from_va  = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr other_va = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr d_va     = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr hit_va   = ds_stack_alloc((u32) sizeof(Hit));

    func_02029398(from_va, (s32) actor);
    func_02029398(other_va, (s32) player);
    vec_sub(DS_PTR(Vec3, d_va), DS_PTR(Vec3, other_va), DS_PTR(Vec3, from_va));
    func_01ff97c4(hit_va, world, from_va, d_va, 0);
    if (DS_FIELD_R(s32, hit_va, 4) >= 0x2000) {
        seen = 1;
    }
    ds_stack_restore(mark);
    return seen;
}

static s32 should_attack(ds_ptr st_va) {
    s32 r = 0;
    if (func_0202925c(DS_FIELD_R(s32, st_va, 0x24u))) {
        ds_ptr actor   = DS_FIELD_R(ds_ptr, st_va, 0x08u);
        ds_ptr game_va = DS_ADDR(data_0210930c);
        ds_ptr player  = DS_FIELD_R(ds_ptr, game_va, 0x4cu);
        ds_ptr mark    = ds_stack_mark();
        ds_ptr dist_va = ds_stack_alloc(4u);

        func_02029324(dist_va, (s32) actor, (s32) player, 0);
        if (DS_FIELD_R(s32, dist_va, 0) < DS_GLOBAL(s32, data_020fdbb4)) {
            if (can_see_player(st_va)) {
                r = 1;
            }
        }
        ds_stack_restore(mark);
    }
    return r;
}

static s32 fx_sqrt(Fx a) {
    return FX_Sqrt(a.v);
}

static Fx fx_mul(s32 a, s32 b) {
    Fx r;
    r.v = (s32) (((s64) a * b + 0x800) >> 12);
    return r;
}

static Vec3 pick_target(ds_ptr st_va) {
    Vec3 res;
    ds_ptr actor = DS_FIELD_R(ds_ptr, st_va, 0x08u);
    ds_ptr zone  = DS_FIELD_R(ds_ptr, actor, 0x6b0u);

    if (zone == 0u) {
        res.x.v = DS_FIELD_R(s32, actor, 0xb0u);
        res.y.v = DS_FIELD_R(s32, actor, 0xb4u);
        res.z.v = DS_FIELD_R(s32, actor, 0xb8u);
        return res;
    } else {
        ds_ptr mark    = ds_stack_mark();
        ds_ptr v0_va   = ds_stack_alloc((u32) sizeof(Vec3));
        ds_ptr v1_va   = ds_stack_alloc((u32) sizeof(Vec3));
        ds_ptr zero_va = ds_stack_alloc((u32) sizeof(Vec3));
        ds_ptr out_va  = ds_stack_alloc((u32) sizeof(Vec3));
        Ang ang;
        s32 r;
        Fx rr;

        vec_init(DS_PTR(Vec3, zero_va), 0, 0, 0);
        r     = (s32) func_02062ae4((u16) fx_sqrt(DS_FIELD_R(Fx, zone, 0x10u)));
        rr    = fx_mul(r, r);
        ang.v = (s16) func_02062ae4(0xffffu);
        func_02042cdc(v0_va, zero_va, rr.v, 0);
        func_02028fb0(v1_va, v0_va, (u16) ang.v);
        func_0200d6d0((s32) out_va, (s32) (zone + 4u), DS_FIELD_R(s32, actor, 0xb4u));
        res.x.v = DS_FIELD_R(s32, out_va, 0u);
        res.y.v = DS_FIELD_R(s32, out_va, 4u);
        res.z.v = DS_FIELD_R(s32, out_va, 8u);
        vec_add(&res, &res, DS_PTR(Vec3, v1_va));
        ds_stack_restore(mark);
        return res;
    }
}

static void wander(ds_ptr st_va) {
    Vec3 p;
    DS_FIELD_W(s32, st_va, 0x00u, 1);
    p = pick_target(st_va);
    DS_FIELD_W(s32, st_va, 0x0cu, p.x.v);
    DS_FIELD_W(s32, st_va, 0x10u, p.y.v);
    DS_FIELD_W(s32, st_va, 0x14u, p.z.v);
    actor_call(DS_FIELD_R(ds_ptr, st_va, 0x08u), 0xbf, 1, 1);
}

static void start_attack(ds_ptr st_va) {
    ds_ptr node_va = (ds_ptr) ((u32) st_va + 0x28u);
    ds_ptr actor   = DS_FIELD_R(ds_ptr, st_va, 0x08u);
    if (DS_FIELD_R(s32, st_va, 0x00u) != 3 && !func_02028534(node_va)) {
        DS_FIELD_W(s32, st_va, 0x00u, 3);
        func_02004acc(actor);
        actor_call(actor, 0xbe, 0, 1);
        func_02029488(actor, 7);
    }
}

static void delete_part(ds_ptr p) {
    if (p != 0u) {
        func_0202897c(p);
        func_0205e84c((s32) p);
    }
}

static s32 any_part(ds_ptr st_va) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (DS_FIELD_R(ds_ptr, st_va, 0x1cu + (i << 2)) != 0u) {
            return 1;
        }
    }
    return 0;
}

static void move_toward(ds_ptr st_va) {
    ds_ptr actor  = DS_FIELD_R(ds_ptr, st_va, 0x08u);
    ds_ptr mark   = ds_stack_mark();
    ds_ptr dv_va  = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr n_va   = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 ap;
    Vec3 stpos;
    ap.x.v    = DS_FIELD_R(s32, actor, 0xb0u);
    ap.y.v    = DS_FIELD_R(s32, actor, 0xb4u);
    ap.z.v    = DS_FIELD_R(s32, actor, 0xb8u);
    stpos.x.v = DS_FIELD_R(s32, st_va, 0x0cu);
    stpos.y.v = DS_FIELD_R(s32, st_va, 0x10u);
    stpos.z.v = DS_FIELD_R(s32, st_va, 0x14u);
    vec_sub(DS_PTR(Vec3, dv_va), &stpos, &ap);
    func_0200ad80(n_va, dv_va);
    actor_step(actor, &ap, DS_PTR(Vec3, n_va));
    ds_stack_restore(mark);
}

static void face_player(ds_ptr st_va) {
    ds_ptr actor   = DS_FIELD_R(ds_ptr, st_va, 0x08u);
    ds_ptr game_va = DS_ADDR(data_0210930c);
    ds_ptr player  = DS_FIELD_R(ds_ptr, game_va, 0x4cu);
    ds_ptr mark    = ds_stack_mark();
    ds_ptr p1_va   = ds_stack_alloc((u32) sizeof(Vec3));
    ds_ptr p2_va   = ds_stack_alloc((u32) sizeof(Vec3));
    Vec3 d;

    func_0202934c(p2_va, (s32) actor);
    func_0202934c(p1_va, (s32) player);
    vec_sub(&d, DS_PTR(Vec3, p1_va), DS_PTR(Vec3, p2_va));
    actor_set_yaw(actor, vec_yaw(&d));
    ds_stack_restore(mark);
}

void func_02042008(ds_ptr self_va) {
    ds_ptr st_va   = DS_FIELD_R(ds_ptr, self_va, 0x10u);
    ds_ptr node_va = (ds_ptr) ((u32) st_va + 0x28u);
    ds_ptr actor;

    if (func_02028534(node_va)) {
        func_02028550(node_va);
        if (!func_02028534(node_va)) {
            actor_call(DS_FIELD_R(ds_ptr, st_va, 0x08u), 0xbd, 1, 1);
        }
    } else {
        if (DS_FIELD_R(s32, st_va, 0x00u) != 0) {
            DS_FIELD_W(s32, st_va, 0x24u, DS_FIELD_R(s32, st_va, 0x24u) + 0x14000);
        }
        face_player(st_va);

        switch (DS_FIELD_R(s32, st_va, 0x00u)) {
            case 0: {
                Vec3 ap;
                actor  = DS_FIELD_R(ds_ptr, st_va, 0x08u);
                ap.x.v = DS_FIELD_R(s32, actor, 0xb0u);
                ap.y.v = DS_FIELD_R(s32, actor, 0xb4u);
                ap.z.v = DS_FIELD_R(s32, actor, 0xb8u);
                if (vec_y(&ap) >= DS_FIELD_R(s32, st_va, 0x10u)) {
                    wander(st_va);
                } else {
                    actor_set_pos_xyz(actor, ap.x.v,
                                      ap.y.v + DS_FIELD_R(s32, DS_ADDR(data_020fe208), 4), ap.z.v);
                }
                break;
            }
            case 1: {
                s64 t;
                s32 dist;
                Vec3 ap;
                s32 dx;
                s32 dy;
                s32 dz;
                actor  = DS_FIELD_R(ds_ptr, st_va, 0x08u);
                ap.x.v = DS_FIELD_R(s32, actor, 0xb0u);
                ap.y.v = DS_FIELD_R(s32, actor, 0xb4u);
                ap.z.v = DS_FIELD_R(s32, actor, 0xb8u);
                dx     = ap.x.v - DS_FIELD_R(s32, st_va, 0x0cu);
                dy     = ap.y.v - DS_FIELD_R(s32, st_va, 0x10u);
                dz     = ap.z.v - DS_FIELD_R(s32, st_va, 0x14u);
                t      = (s64) dy * dy;
                t += (s64) dx * dx + (s64) dz * dz;
                DS_MMIO_W16(DS_REG_SQRTCNT, 1u);
                DS_MMIO_W32(DS_REG_SQRT_PARAM, (u32) ((u64) t << 2));
                DS_MMIO_W32(DS_REG_SQRT_PARAM + 4u, (u32) (((u64) t << 2) >> 32));
                while ((DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) != 0u) {
                }
                dist = ((s32) DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
                if (dist <= 0x1000) {
                    DS_FIELD_W(s32, st_va, 0x18u, func_02062a7c(0x18, 0x28));
                    DS_FIELD_W(s32, st_va, 0x00u, 2);
                } else if (should_attack(st_va)) {
                    start_attack(st_va);
                } else {
                    move_toward(st_va);
                }
                break;
            }
            case 2:
                if (should_attack(st_va)) {
                    start_attack(st_va);
                } else {
                    s32 rem = DS_FIELD_R(s32, st_va, 0x18u) - 1;
                    DS_FIELD_W(s32, st_va, 0x18u, rem);
                    if (rem <= 0) {
                        wander(st_va);
                    }
                }
                break;
            case 3: {
                ds_ptr game_va = DS_ADDR(data_0210930c);
                ds_ptr player  = DS_FIELD_R(ds_ptr, game_va, 0x4cu);
                s32 see_ok     = 0;
                DS_FIELD_W(s32, st_va, 0x24u, 0);
                func_0202915c((s32) DS_FIELD_R(ds_ptr, st_va, 0x08u), (s32) player);
                actor = DS_FIELD_R(ds_ptr, st_va, 0x08u);
                if (DS_FIELD_R(u16, actor, 0x182u) == 0xbeu &&
                    ((DS_FIELD_R(u16, actor, 0x14eu) >> 1) & 1u) != 1u) {
                    ds_ptr mark    = ds_stack_mark();
                    ds_ptr dist_va = ds_stack_alloc(4u);
                    func_02029324(dist_va, (s32) actor, (s32) player, 0);
                    if (DS_FIELD_R(s32, dist_va, 0) < DS_GLOBAL(s32, data_020fdbb4)) {
                        see_ok = can_see_player(st_va);
                    }
                    ds_stack_restore(mark);
                }
                if (see_ok) {
                    if (any_part(st_va)) {
                        u32 i;
                        for (i = 0; i < 2; i++) {
                            func_020289dc(DS_FIELD_R(ds_ptr, st_va, 0x1cu + (i << 2)));
                        }
                    }
                } else {
                    u32 i;
                    actor = DS_FIELD_R(ds_ptr, st_va, 0x08u);
                    if (DS_FIELD_R(u16, actor, 0x182u) == 0xbeu) {
                        actor_call(actor, 0, 1, 1);
                    }
                    for (i = 0; i < 2; i++) {
                        ds_ptr part = DS_FIELD_R(ds_ptr, st_va, 0x1cu + (i << 2));
                        if (part != 0u) {
                            delete_part(part);
                            DS_FIELD_W(ds_ptr, st_va, 0x1cu + (i << 2), 0u);
                        }
                    }
                    wander(st_va);
                }
                break;
            }
            default:
                break;
        }
    }

    if (DS_FIELD_R(u8, self_va, 0x0cu) & 2u) {
        ds_ptr parent = DS_FIELD_R(ds_ptr, self_va, 0x04u);
        func_0204a62c((ds_ptr) ((u32) parent + 0x5ceu), parent);
    }
}
