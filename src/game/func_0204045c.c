/* Lowered from lsw2-cpp (func_0204045c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Struct offsets verified against USA ARM9 (0x0204045c..0x02041c84):
 * - Ctl:   +0x04 ent, +0x0c flags (u8), +0x10 st
 * - State: +0x00 state, +0x04 sub, +0x08 owner, +0x0c ent, +0x10 other,
 *          +0x14 vel, +0x20 timer_a, +0x24 dist, +0x28 start, +0x34 speed,
 *          +0x38 dir, +0x44 counter, +0x48 x48, +0x50 parts[2], +0x58 timer_b,
 *          +0x5c x5c, +0x6c link (Link: list/next), +0x74 mode, +0x78 v78,
 *          +0x84 a, +0x90 b
 * - Owner: +0x0c flags (u8)
 * - Ent:   +0x00 vtable (slot 0x24: anim(ent, id, a, b, 0)),
 *          +0x04 Link base (Ent* <-> Link* offset +/- 4),
 *          +0x0c type (u16), +0x40 b40 (u8), +0x41 b41 (u8), +0x54 held (Link*),
 *          +0xb0 pos (ds_vec3), +0xca ang (u16), +0xd1 dirty (u8),
 *          +0x14e flags (bit 1 = landed), +0x182 anim_id (u16),
 *          +0x212 kind (u16), +0x214 obj214 (u8), +0x5e0 sub5e0, +0x6ac grab
 * - Game (data_0210930c): +0x4c player, +0x68 level -> +0x384 world
 */

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

static inline s32 fx_abs(s32 v) {
    return v < 0 ? -v : v;
}

static inline s32 fx_min(s32 a, s32 b) {
    return a < b ? a : b;
}

static inline s32 fx_max(s32 a, s32 b) {
    return a < b ? b : a;
}

static inline s32 hw_sqrt(s64 t) {
    u32 r = ds_hw_sqrt64((u64)t << 2);
    return (s32)(((s64)(s32)r + 1) >> 1);
}

static inline s32 vec_dist_va(ds_ptr a_va, ds_ptr b_va) {
    const ds_vec3 *a = DS_PTR(ds_vec3, a_va);
    const ds_vec3 *b = DS_PTR(ds_vec3, b_va);
    s32 dy           = a->y - b->y;
    s32 dx           = a->x - b->x;
    s32 dz           = a->z - b->z;
    s64 t            = (s64)dz * dz + (s64)dx * dx + (s64)dy * dy;
    return hw_sqrt(t);
}

static inline s32 vec_len(const ds_vec3 *v) {
    s64 t = (s64)v->x * v->x + (s64)v->y * v->y + (s64)v->z * v->z;
    return hw_sqrt(t);
}

static inline void ent_set_pos(ds_ptr ent_va, ds_ptr pos_va) {
    ds_ptr ent_pos_va  = ent_va + 0xb0u;
    const ds_vec3 *cur = DS_PTR(ds_vec3, ent_pos_va);
    const ds_vec3 *src = DS_PTR(ds_vec3, pos_va);
    if (cur->x != src->x || cur->y != src->y || cur->z != src->z) {
        if (ent_pos_va != pos_va) {
            ds_vec3 *dst = DS_PTR(ds_vec3, ent_pos_va);
            dst->x       = src->x;
            dst->y       = src->y;
            dst->z       = src->z;
        }
        DS_FIELD_W(u8, ent_va, 0xd1u, 1u);
    }
}

static inline void ent_anim(ds_ptr ent_va, s32 id, s32 a, s32 b) {
    DS_VCALL(ent_va, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), ent_va, id, a, b, 0);
}

static inline u32 ent_landed(ds_ptr ent_va) {
    return ((u32)DS_FIELD_R(u16, ent_va, 0x14eu) << 30) >> 31;
}

static inline ds_ptr link_owner(ds_ptr link_va) {
    return (link_va != 0u) ? (link_va - 4u) : 0u;
}

static inline ds_ptr ent_to_link(ds_ptr ent_va) {
    return (ent_va != 0u) ? (ent_va + 4u) : 0u;
}

static inline ds_ptr held_item(ds_ptr player_va) {
    if (DS_FIELD_R(u8, player_va, 0x40u) != 0u && DS_FIELD_R(u8, player_va, 0x41u) != 0u) {
        ds_ptr held = link_owner(DS_FIELD_R(ds_ptr, player_va, 0x54u));
        if (held != 0u) {
            return held;
        }
    }
    return 0u;
}

static inline void link_remove(ds_ptr link_va) {
    ds_ptr list_va = DS_FIELD_R(ds_ptr, link_va, 0x0u);
    if (list_va != 0u) {
        ds_ptr pp_va = list_va;
        ds_ptr n_va  = DS_FIELD_R(ds_ptr, pp_va, 0x0u);
        while (n_va != link_va) {
            pp_va = n_va + 4u;
            n_va  = DS_FIELD_R(ds_ptr, n_va, 0x4u);
        }
        DS_FIELD_W(ds_ptr, pp_va, 0x0u, DS_FIELD_R(ds_ptr, link_va, 0x4u));
    }
}

static inline void link_set(ds_ptr link_va, ds_ptr list_va) {
    link_remove(link_va);
    if (list_va != 0u) {
        DS_FIELD_W(ds_ptr, link_va, 0x0u, list_va);
        DS_FIELD_W(ds_ptr, link_va, 0x4u, DS_FIELD_R(ds_ptr, list_va, 0x0u));
        DS_FIELD_W(ds_ptr, list_va, 0x0u, link_va);
    } else {
        DS_FIELD_W(ds_ptr, link_va, 0x0u, 0u);
        DS_FIELD_W(ds_ptr, link_va, 0x4u, 0u);
    }
}

static inline ds_ptr get_player(void) {
    return DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu);
}

static inline ds_ptr get_world(void) {
    ds_ptr level_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u);
    return DS_FIELD_R(ds_ptr, level_va, 0x384u);
}

static inline u32 touching_player(ds_ptr st_va) {
    ds_ptr owner_va = DS_FIELD_R(ds_ptr, st_va, 0x8u);
    if ((DS_FIELD_R(u8, owner_va, 0xcu) & 2u) != 0u) {
        if (func_02028068(DS_FIELD_R(ds_ptr, st_va, 0xcu), get_player()) != 0) {
            return 1u;
        }
    }
    return 0u;
}

static inline u32 grab_check(ds_ptr st_va) {
    if (touching_player(st_va) != 0u && DS_FIELD_R(s32, st_va, 0x0u) != 5) {
        return 1u;
    }
    return 0u;
}

static inline s32 get_dist_to_player(ds_ptr ent_va, ds_ptr player_va) {
    ds_ptr mark   = ds_stack_mark();
    ds_ptr out_va = ds_stack_alloc(4u);
    s32 dist;
    func_02029324(out_va, (s32)ent_va, (s32)player_va, 0);
    dist = DS_FIELD_R(s32, out_va, 0x0u);
    ds_stack_restore(mark);
    return dist;
}

static inline u32 near_spot(ds_ptr st_va) {
    ds_ptr ent_va = DS_FIELD_R(ds_ptr, st_va, 0xcu);
    s32 d;
    ds_ptr spot_va;
    ds_ptr mark;
    ds_ptr origin_va;
    u32 ok;

    if (func_0202925c(DS_FIELD_R(s32, st_va, 0x20u)) == 0) {
        return 0u;
    }
    d = get_dist_to_player(ent_va, get_player());
    if (d < DS_FIELD_R(s32, DS_ADDR(data_020fe1cc), 0x8u) ||
        d > DS_FIELD_R(s32, DS_ADDR(data_020fe1cc), 0x0u)) {
        return 0u;
    }
    spot_va   = func_0203fecc(ent_va + 0xb0u);
    mark      = ds_stack_mark();
    origin_va = ds_stack_alloc(12u);
    func_02029398(origin_va, ent_va);
    ds_stack_restore(mark);

    ok = (spot_va != 0u) ? 1u : 0u;
    if (ok != 0u) {
        ok = (vec_dist_va(spot_va + 0xb0u, ent_va + 0xb0u) <
              DS_FIELD_R(s32, DS_ADDR(data_020fe1cc), 0x4u))
                 ? 1u
                 : 0u;
    }
    return ok;
}

static inline u32 player_in_reach(ds_ptr st_va) {
    ds_ptr ent_va    = DS_FIELD_R(ds_ptr, st_va, 0xcu);
    ds_ptr player_va = get_player();
    u32 ok           = 0u;

    if (get_dist_to_player(ent_va, player_va) < DS_GLOBAL(s32, data_020fdbb4)) {
        ds_ptr mark    = ds_stack_mark();
        ds_ptr from_va = ds_stack_alloc(12u);
        ds_ptr to_va   = ds_stack_alloc(12u);
        ds_ptr d_va    = ds_stack_alloc(12u);
        ds_ptr hit_va  = ds_stack_alloc(8u);
        ds_vec3 *from;
        ds_vec3 *to;
        ds_vec3 *d;

        func_02029398(from_va, ent_va);
        func_02029398(to_va, player_va);
        from = DS_PTR(ds_vec3, from_va);
        to   = DS_PTR(ds_vec3, to_va);
        d    = DS_PTR(ds_vec3, d_va);
        d->x = to->x - from->x;
        d->y = to->y - from->y;
        d->z = to->z - from->z;
        func_01ff97c4(hit_va, get_world(), from_va, d_va, 0);
        if (DS_FIELD_R(s32, hit_va, 0x4u) >= 0x2000) {
            ok = 1u;
        }
        ds_stack_restore(mark);
    }
    return ok;
}

static inline u32 sees_player(ds_ptr st_va) {
    if (func_0202925c(DS_FIELD_R(s32, st_va, 0x58u)) != 0) {
        if (player_in_reach(st_va) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

static inline void face(ds_ptr st_va, s32 x, s32 z) {
    u16 a = (u16)func_020985d8(x, z);
    func_0202921c(DS_FIELD_R(ds_ptr, st_va, 0xcu), a);
}

static inline void move_start(ds_ptr st_va, ds_ptr tgt_va, s32 speed) {
    ds_ptr other_va  = DS_FIELD_R(ds_ptr, st_va, 0x10u);
    ds_ptr op_va     = other_va + 0xb0u;
    ds_ptr mark      = ds_stack_mark();
    ds_ptr d_va      = ds_stack_alloc(12u);
    ds_ptr n_va      = ds_stack_alloc(12u);
    const ds_vec3 *tgt = DS_PTR(ds_vec3, tgt_va);
    const ds_vec3 *op  = DS_PTR(ds_vec3, op_va);
    ds_vec3 *start     = DS_PTR(ds_vec3, st_va + 0x28u);
    ds_vec3 *d         = DS_PTR(ds_vec3, d_va);
    ds_vec3 *n;
    ds_vec3 *dir;

    DS_FIELD_W(s32, st_va, 0x24u, vec_dist_va(tgt_va, op_va));
    if (st_va + 0x28u != tgt_va) {
        start->x = tgt->x;
        start->y = tgt->y;
        start->z = tgt->z;
    }
    DS_FIELD_W(s32, st_va, 0x34u, speed);
    d->x = tgt->x - op->x;
    d->y = tgt->y - op->y;
    d->z = tgt->z - op->z;
    func_0200ad80(n_va, d_va);
    n   = DS_PTR(ds_vec3, n_va);
    dir = DS_PTR(ds_vec3, st_va + 0x38u);
    if (st_va + 0x38u != n_va) {
        dir->x = n->x;
        dir->y = n->y;
        dir->z = n->z;
    }
    ds_stack_restore(mark);
}

static inline void move_step(ds_ptr st_va) {
    ds_ptr other_va = DS_FIELD_R(ds_ptr, st_va, 0x10u);
    ds_ptr op_va    = other_va + 0xb0u;
    s32 dist        = DS_FIELD_R(s32, st_va, 0x24u);
    s32 speed       = DS_FIELD_R(s32, st_va, 0x34u);
    s32 t           = FX_Div(vec_dist_va(st_va + 0x28u, op_va), dist);
    s32 v           = ((t < 0x800) ? fx_mul(t, speed) : fx_mul(0x1000 - t, speed)) + 0x333;
    ds_ptr mark     = ds_stack_mark();
    ds_ptr np_va    = ds_stack_alloc(12u);
    const ds_vec3 *op  = DS_PTR(ds_vec3, op_va);
    const ds_vec3 *dir = DS_PTR(ds_vec3, st_va + 0x38u);
    ds_vec3 *np        = DS_PTR(ds_vec3, np_va);

    np->x = op->x + fx_mul(dir->x, v);
    np->y = op->y + fx_mul(dir->y, v);
    np->z = op->z + fx_mul(dir->z, v);
    ent_set_pos(other_va, np_va);
    ds_stack_restore(mark);
}

static inline void throw_at_player(ds_ptr st_va) {
    ds_ptr other_va  = DS_FIELD_R(ds_ptr, st_va, 0x10u);
    ds_ptr player_va = get_player();
    ds_ptr mark      = ds_stack_mark();
    ds_ptr from_va   = ds_stack_alloc(12u);
    ds_ptr to_va     = ds_stack_alloc(12u);
    ds_ptr d_va      = ds_stack_alloc(12u);
    ds_ptr n_va      = ds_stack_alloc(12u);
    const ds_vec3 *from;
    const ds_vec3 *to;
    const ds_vec3 *n;
    ds_vec3 *d;
    ds_vec3 *vel;
    s32 k;

    func_02029398(from_va, other_va);
    func_02029398(to_va, player_va);
    from   = DS_PTR(ds_vec3, from_va);
    to     = DS_PTR(ds_vec3, to_va);
    d      = DS_PTR(ds_vec3, d_va);
    d->x   = to->x - from->x;
    d->y   = to->y - from->y;
    d->z   = to->z - from->z;
    func_0200ad80(n_va, d_va);
    n      = DS_PTR(ds_vec3, n_va);
    k      = DS_FIELD_R(s32, DS_ADDR(data_020fe1cc), 0xcu);
    vel    = DS_PTR(ds_vec3, st_va + 0x14u);
    vel->x = fx_mul(n->x, k);
    vel->y = fx_mul(n->y, k);
    vel->z = fx_mul(n->z, k);
    ds_stack_restore(mark);
}

static inline u32 any_part(ds_ptr st_va) {
    u32 i;
    for (i = 0u; i < 2u; i++) {
        if (DS_FIELD_R(ds_ptr, st_va, 0x50u + i * 4u) != 0u) {
            return 1u;
        }
    }
    return 0u;
}

void func_0204045c(ds_ptr arg0) {
    ds_ptr st_va = DS_FIELD_R(ds_ptr, arg0, 0x10u);
    s32 mode;

    func_02027ffc(st_va + 0x48u);
    func_02028550(st_va + 0x5cu);

    mode = DS_FIELD_R(s32, st_va, 0x74u);
    if (mode == 1) {
        DS_FIELD_R(s32, st_va, 0x20u) += 0x14000;
    } else if (mode == 0) {
        ds_ptr ent_va     = DS_FIELD_R(ds_ptr, st_va, 0xcu);
        ds_ptr mark       = ds_stack_mark();
        ds_ptr initial_va = ds_stack_alloc(12u);
        func_0200d6d0((s32)initial_va, (s32)(st_va + 0x78u), DS_FIELD_R(s32, ent_va, 0xb4u));
        ent_set_pos(DS_FIELD_R(ds_ptr, st_va, 0xcu), initial_va);
        ds_stack_restore(mark);
        DS_FIELD_R(s32, st_va, 0x58u) += 0x14000;
    }

    switch (DS_FIELD_R(s32, st_va, 0x0u)) {
    case 0: {
        ds_ptr ent_va = DS_FIELD_R(ds_ptr, st_va, 0xcu);
        ds_ptr pl_va;
        ds_ptr item_va;
        ds_ptr grab_ent;

        if (grab_check(st_va) != 0u) {
            func_0202817c(ent_va, get_player());
            DS_FIELD_W(s32, st_va, 0x0u, 5);
            DS_FIELD_W(s32, st_va, 0x44u, 0x2d);
            break;
        }
        if (get_dist_to_player(ent_va, get_player()) < 0x8000) {
            DS_FIELD_W(s32, st_va, 0x0u, 2);
            break;
        }
        if (near_spot(st_va) != 0u) {
            DS_FIELD_W(s32, st_va, 0x0u, 3);
            DS_FIELD_W(s32, st_va, 0x4u, 0);
            break;
        }
        if (sees_player(st_va) != 0u) {
            if (DS_FIELD_R(s32, st_va, 0x0u) == 4 || func_02028534(st_va + 0x5cu) != 0) {
                break;
            }
            DS_FIELD_W(s32, st_va, 0x0u, 4);
            func_02004acc(ent_va);
            ent_anim(ent_va, 0x18, 0, 1);
            func_02029488(ent_va, 7);
            break;
        }

        item_va = 0u;
        pl_va   = get_player();
        if (pl_va != 0u) {
            ds_ptr mark         = ds_stack_mark();
            ds_ptr held_from_va = ds_stack_alloc(12u);
            ds_ptr h_va         = held_item(pl_va);
            if (h_va != 0u && DS_FIELD_R(u16, h_va, 0xcu) == 4u) {
                item_va = h_va;
            }
            func_02029398(held_from_va, ent_va);
            if (item_va != 0u && DS_FIELD_R(u16, item_va, 0x212u) == 0x13bu) {
                ds_ptr held_to_va    = ds_stack_alloc(12u);
                ds_ptr held_delta_va = ds_stack_alloc(12u);
                ds_ptr hit_va        = ds_stack_alloc(8u);
                const ds_vec3 *hf    = DS_PTR(ds_vec3, held_from_va);
                const ds_vec3 *ht;
                ds_vec3 *hd;

                func_02029398(held_to_va, pl_va);
                ht    = DS_PTR(ds_vec3, held_to_va);
                hd    = DS_PTR(ds_vec3, held_delta_va);
                hd->x = ht->x - hf->x;
                hd->y = ht->y - hf->y;
                hd->z = ht->z - hf->z;
                func_01ff97c4(hit_va, get_world(), held_from_va, held_delta_va, 0);
                if (DS_FIELD_R(s32, hit_va, 0x4u) >= 0x2000) {
                    goto keep_item;
                }
            }
            item_va = 0u;
        keep_item:
            ds_stack_restore(mark);
        }
        link_set(st_va + 0x6cu, ent_to_link(item_va));

        grab_ent = link_owner(DS_FIELD_R(ds_ptr, st_va, 0x6cu));
        if (grab_ent != 0u) {
            ds_ptr obj;
            DS_FIELD_W(s32, st_va, 0x0u, 6);
            DS_FIELD_W(ds_ptr, ent_va, 0x6acu, grab_ent);
            obj = func_0205e80c(0x1cu, 1u, 4);
            if (obj != 0u) {
                ds_ptr grab_arg = link_owner(DS_FIELD_R(ds_ptr, st_va, 0x6cu));
                func_020385cc(obj, ent_va, (s32)grab_arg);
            }
            func_0202c1a8((s32)(ent_va + 0x5e0u), (s32)obj);
            break;
        }

        if (DS_FIELD_R(s32, st_va, 0x74u) == 1) {
            const ds_vec3 *a = DS_PTR(ds_vec3, st_va + 0x84u);
            const ds_vec3 *b = DS_PTR(ds_vec3, st_va + 0x90u);
            s32 dx           = b->x - a->x;
            s32 dy           = b->y - a->y;
            s32 dz           = b->z - a->z;
            s64 t            = (s64)dz * dz + (s64)dx * dx + (s64)dy * dy;
            s32 len          = hw_sqrt(t);
            ds_ptr mark      = ds_stack_mark();
            ds_ptr dir_va    = ds_stack_alloc(12u);
            ds_ptr up_va     = ds_stack_alloc(12u);
            ds_ptr side_va   = ds_stack_alloc(12u);
            ds_ptr pp_va     = ds_stack_alloc(12u);
            ds_ptr ep_va     = ds_stack_alloc(12u);
            ds_vec3 *dir     = DS_PTR(ds_vec3, dir_va);
            ds_vec3 *up      = DS_PTR(ds_vec3, up_va);
            const ds_vec3 *side;
            const ds_vec3 *pp;
            const ds_vec3 *ep;
            s32 rx, ry, rz;
            s32 dot;

            dir->z = FX_Div(dz, len);
            dir->y = FX_Div(dy, len);
            dir->x = FX_Div(dx, len);
            up->x  = 0;
            up->y  = 0x1000;
            up->z  = 0;
            func_02039eec(side_va, dir_va, up_va);
            func_0202934c(pp_va, get_player());
            func_0202934c(ep_va, ent_va);
            side = DS_PTR(ds_vec3, side_va);
            pp   = DS_PTR(ds_vec3, pp_va);
            ep   = DS_PTR(ds_vec3, ep_va);
            rx   = pp->x - a->x;
            ry   = pp->y - a->y;
            rz   = pp->z - a->z;
            dot  = (s32)(((s64)rx * side->x + (s64)ry * side->y + (s64)rz * side->z + 0x800) >> 12);
            if (fx_abs(dot) < 0xc000) {
                if (pp->y >= a->y - 0x14000) {
                    face(st_va, pp->x - ep->x, pp->z - ep->z);
                }
            } else {
                ds_ptr proj_va = ds_stack_alloc(12u);
                ds_ptr flat_va = ds_stack_alloc(12u);
                ds_vec3 *proj_v;
                const ds_vec3 *flat;
                s32 proj = (s32)(((s64)rx * dir->x + (s64)ry * dir->y + (s64)rz * dir->z + 0x800) >> 12);
                s32 l    = fx_min(len, fx_max(0, proj));
                s32 px   = a->x + fx_mul(dir->x, l);
                s32 py   = a->y + fx_mul(dir->y, l);
                s32 pz   = a->z + fx_mul(dir->z, l);

                proj_v    = DS_PTR(ds_vec3, proj_va);
                proj_v->x = px - ep->x;
                proj_v->y = py - ep->y;
                proj_v->z = pz - ep->z;
                func_0200d6d0((s32)flat_va, (s32)proj_va, 0);
                flat = DS_PTR(ds_vec3, flat_va);
                if (vec_len(flat) > 0x10000) {
                    face(st_va, proj_v->x, proj_v->z);
                }
            }
            ds_stack_restore(mark);
        }
        break;
    }

    case 1: {
        s32 counter = DS_FIELD_R(s32, st_va, 0x44u) - 1;
        DS_FIELD_W(s32, st_va, 0x44u, counter);
        if (counter <= 0) {
            DS_FIELD_W(s32, st_va, 0x0u, 0);
        }
        break;
    }

    case 2: {
        ds_ptr ent_va = DS_FIELD_R(ds_ptr, st_va, 0xcu);
        ds_ptr pl_va  = get_player();

        if (grab_check(st_va) != 0u) {
            func_0202817c(ent_va, pl_va);
            DS_FIELD_W(s32, st_va, 0x0u, 5);
            DS_FIELD_W(s32, st_va, 0x44u, 0x2d);
            break;
        }
        if (get_dist_to_player(ent_va, pl_va) > 0x8000) {
            DS_FIELD_W(s32, st_va, 0x0u, 0);
            break;
        }
        if (DS_FIELD_R(u16, ent_va, 0x182u) == 0x23u && ent_landed(ent_va) == 1u) {
            DS_FIELD_W(s32, st_va, 0x0u, 0);
            break;
        }
        func_0202915c((s32)ent_va, (s32)pl_va);
        func_02028010((s32)(st_va + 0x48u), (s32)ent_va, 0x800);
        break;
    }

    case 3: {
        DS_FIELD_W(s32, st_va, 0x20u, 0);
        switch (DS_FIELD_R(s32, st_va, 0x4u)) {
        case 0: {
            ds_ptr ent_va  = DS_FIELD_R(ds_ptr, st_va, 0xcu);
            ds_ptr spot_va = func_0203fecc(ent_va + 0xb0u);
            ds_ptr mark;
            ds_ptr spawn_va;
            const ds_vec3 *spot_pos;
            ds_vec3 *spawn;
            ds_ptr other_va;

            if (spot_va == 0u) {
                DS_FIELD_W(s32, st_va, 0x0u, 0);
                break;
            }
            func_02029198((s32)ent_va, (s32)(spot_va + 0xb0u));
            ent_anim(ent_va, 0xf, 1, 1);
            ent_anim(spot_va, 0x56, 0, 1);

            mark     = ds_stack_mark();
            spawn_va = ds_stack_alloc(12u);
            spot_pos = DS_PTR(ds_vec3, spot_va + 0xb0u);
            spawn    = DS_PTR(ds_vec3, spawn_va);
            spawn->x = spot_pos->x;
            spawn->y = spot_pos->y + DS_FIELD_R(s32, DS_ADDR(data_020fe1cc), 0x14u);
            spawn->z = spot_pos->z;
            other_va = func_0203ffbc(spawn_va);
            ds_stack_restore(mark);

            DS_FIELD_W(ds_ptr, st_va, 0x10u, other_va);
            ent_anim(other_va, 0x56, 0, 1);
            DS_FIELD_W(s32, st_va, 0x4u, 1);
            break;
        }

        case 1: {
            ds_ptr other_va = DS_FIELD_R(ds_ptr, st_va, 0x10u);
            ds_ptr mark;
            ds_ptr raised_va;
            const ds_vec3 *op;
            ds_vec3 *raised;

            if (ent_landed(other_va) != 1u) {
                break;
            }
            mark      = ds_stack_mark();
            raised_va = ds_stack_alloc(12u);
            op        = DS_PTR(ds_vec3, other_va + 0xb0u);
            raised    = DS_PTR(ds_vec3, raised_va);
            raised->x = op->x;
            raised->y = op->y + DS_FIELD_R(s32, DS_ADDR(data_020fe1cc), 0x10u);
            raised->z = op->z;
            move_start(st_va, raised_va, 0x3000);
            ds_stack_restore(mark);
            DS_FIELD_W(s32, st_va, 0x4u, 2);
            break;
        }

        case 2: {
            ds_ptr other_va = DS_FIELD_R(ds_ptr, st_va, 0x10u);
            if (vec_dist_va(other_va + 0xb0u, st_va + 0x28u) < 0x333) {
                DS_FIELD_W(s32, st_va, 0x44u, 1);
                DS_FIELD_W(s32, st_va, 0x4u, 3);
            } else {
                move_step(st_va);
            }
            break;
        }

        case 3: {
            s32 counter = DS_FIELD_R(s32, st_va, 0x44u) - 1;
            ds_ptr ent_va;
            ds_ptr other_va;
            ds_ptr mark;
            ds_ptr offset_va;
            ds_ptr turned_va;
            ds_ptr toward_va;
            ds_vec3 *offset;
            const ds_vec3 *ep;
            const ds_vec3 *turned;
            ds_vec3 *toward;

            DS_FIELD_W(s32, st_va, 0x44u, counter);
            if (counter > 0) {
                break;
            }
            other_va = DS_FIELD_R(ds_ptr, st_va, 0x10u);
            ent_va   = DS_FIELD_R(ds_ptr, st_va, 0xcu);
            ent_anim(other_va, 0x58, 1, 1);

            mark      = ds_stack_mark();
            offset_va = ds_stack_alloc(12u);
            turned_va = ds_stack_alloc(12u);
            toward_va = ds_stack_alloc(12u);
            offset    = DS_PTR(ds_vec3, offset_va);
            offset->x = 0;
            offset->y = 0x8000;
            offset->z = 0x8000;
            func_02028fb0(turned_va, offset_va, DS_FIELD_R(u16, ent_va, 0xcau));
            ep        = DS_PTR(ds_vec3, ent_va + 0xb0u);
            turned    = DS_PTR(ds_vec3, turned_va);
            toward    = DS_PTR(ds_vec3, toward_va);
            toward->x = ep->x + turned->x;
            toward->y = ep->y + turned->y;
            toward->z = ep->z + turned->z;
            move_start(st_va, toward_va, 0x3000);
            ds_stack_restore(mark);

            throw_at_player(st_va);
            DS_FIELD_W(s32, st_va, 0x4u, 6);
            break;
        }

        case 4: {
            ds_ptr other_va = DS_FIELD_R(ds_ptr, st_va, 0x10u);
            if (vec_dist_va(other_va + 0xb0u, st_va + 0x28u) < 0x333) {
                DS_FIELD_W(s32, st_va, 0x44u, 0x10);
                DS_FIELD_W(s32, st_va, 0x4u, 5);
            } else {
                move_step(st_va);
            }
            break;
        }

        case 5: {
            s32 counter = DS_FIELD_R(s32, st_va, 0x44u) - 1;
            DS_FIELD_W(s32, st_va, 0x44u, counter);
            if (counter > 0) {
                break;
            }
            throw_at_player(st_va);
            DS_FIELD_W(s32, st_va, 0x4u, 6);
            break;
        }

        case 6: {
            ds_ptr ent_va   = DS_FIELD_R(ds_ptr, st_va, 0xcu);
            ds_ptr other_va = DS_FIELD_R(ds_ptr, st_va, 0x10u);
            ds_ptr mark     = ds_stack_mark();
            ds_ptr pr_va    = ds_stack_alloc(0x1cu);
            ds_ptr step_va  = ds_stack_alloc(12u);
            const ds_vec3 *op;
            const ds_vec3 *vel;
            ds_vec3 *step;
            ds_ptr hit_va;

            func_02029198((s32)ent_va, (s32)(other_va + 0xb0u));
            func_0203fe38(pr_va, other_va, st_va + 0x14u);
            hit_va = DS_FIELD_R(ds_ptr, pr_va, 0x18u);
            if (DS_FIELD_R(s32, pr_va, 0x10u) <= 0x1000 && hit_va != ent_va) {
                func_0204003c(ent_va, hit_va);
                DS_FIELD_W(u8, other_va, 0x214u, 0x19u);
                ent_anim(ent_va, 0, 0, 1);
                DS_FIELD_W(s32, st_va, 0x0u, 0);
            }
            op      = DS_PTR(ds_vec3, other_va + 0xb0u);
            vel     = DS_PTR(ds_vec3, st_va + 0x14u);
            step    = DS_PTR(ds_vec3, step_va);
            step->x = op->x + vel->x;
            step->y = op->y + vel->y;
            step->z = op->z + vel->z;
            ent_set_pos(other_va, step_va);
            ds_stack_restore(mark);
            break;
        }
        }
        break;
    }

    case 4: {
        ds_ptr ent_va = DS_FIELD_R(ds_ptr, st_va, 0xcu);
        DS_FIELD_W(s32, st_va, 0x58u, 0);
        func_0202915c((s32)ent_va, (s32)get_player());
        if (DS_FIELD_R(u16, ent_va, 0x182u) != 0x18u || ent_landed(ent_va) == 1u ||
            player_in_reach(st_va) == 0u) {
            u32 i;
            if (DS_FIELD_R(u16, ent_va, 0x182u) == 0x18u) {
                ent_anim(ent_va, 0, 1, 1);
            }
            for (i = 0u; i < 2u; i++) {
                ds_ptr p = DS_FIELD_R(ds_ptr, st_va, 0x50u + i * 4u);
                if (p != 0u) {
                    func_0202897c(p);
                    func_0205e84c((s32)p);
                    DS_FIELD_W(ds_ptr, st_va, 0x50u + i * 4u, 0u);
                }
            }
            func_02007e14(ent_va);
            DS_FIELD_W(s32, st_va, 0x0u, 0);
        } else if (any_part(st_va) != 0u) {
            u32 i;
            for (i = 0u; i < 2u; i++) {
                func_020289dc(DS_FIELD_R(ds_ptr, st_va, 0x50u + i * 4u));
            }
        }
        break;
    }

    case 5: {
        s32 counter  = DS_FIELD_R(s32, st_va, 0x44u) - 1;
        ds_ptr pl_va = get_player();
        DS_FIELD_W(s32, st_va, 0x44u, counter);
        if (counter > 0) {
            func_020281dc(DS_FIELD_R(ds_ptr, st_va, 0xcu), pl_va);
        }
        if (DS_FIELD_R(u8, pl_va, 0x40u) != 0u) {
            func_02029468((s32)pl_va);
            DS_FIELD_W(s32, st_va, 0x0u, 0);
        }
        break;
    }

    case 6: {
        ds_ptr owner_va;
        func_020291d4(DS_FIELD_R(ds_ptr, st_va, 0xcu), 1u);
        owner_va = DS_FIELD_R(ds_ptr, st_va, 0x8u);
        if ((DS_FIELD_R(u8, owner_va, 0xcu) & 2u) != 0u) {
            DS_FIELD_W(s32, st_va, 0x0u, 0);
        }
        break;
    }
    }

    if ((DS_FIELD_R(u8, arg0, 0xcu) & 2u) != 0u) {
        ds_ptr ctl_ent = DS_FIELD_R(ds_ptr, arg0, 0x4u);
        func_0204a62c(ctl_ent + 0x5ceu, ctl_ent);
    }
}
