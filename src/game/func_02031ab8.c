/* Converted from lsw2-cpp (func_02031ab8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Self {
    u8 pad0[4];
    ds_ptr ent; /* +0x04 */
    u8 pad8[0x1f - 0x8];
    u8 cooldown; /* +0x1f */
    u8 pad20[0x30 - 0x20];
    u16 aim_offset; /* +0x30 */
} Self;

enum {
    NEAR_RADIUS    = 0x64000,  /* 100.0 */
    FAR_RADIUS     = 0x15e000, /* 350.0 */
    QUARTER_TURN   = 0x4000,   /* 90 degrees */
    SIXTH_TURN     = 0x2aaa,   /* 60 degrees */
    COOLDOWN_RESET = 10
};

static inline ds_ptr cur_slot_head(void) {
    ds_ptr slot_va = DS_ADDR(data_021019f4) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u;
    return DS_FIELD_R(ds_ptr, slot_va, 4u);
}

static inline s32 dist_check(ds_ptr a_pos_va, ds_ptr b_pos_va, s32 radius, s32 *out_dist) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr dist_va = ds_stack_alloc(4u);
    DS_FIELD_W(s32, dist_va, 0u, 0);
    s32 ok = func_0200f5d0(a_pos_va, b_pos_va, radius, dist_va);
    *out_dist = DS_FIELD_R(s32, dist_va, 0u);
    ds_stack_restore(sp_mark);
    return ok;
}

static inline s32 aim_delta(ds_ptr ent_va, ds_ptr o_va, u16 want) {
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr yaw_va = ds_stack_alloc(4u);
    u16 got;
    s32 d;

    func_0201811c(yaw_va, ent_va, o_va, 0);
    got = DS_FIELD_R(u16, yaw_va, 0u);
    ds_stack_restore(sp_mark);

    d = (s16)(u16)(got - want);
    if (d < 0) {
        d = -d;
    }
    return d;
}

static inline s32 aim_err(Self *self, ds_ptr target_va) {
    u16 want = (u16)(DS_FIELD_R(u16, self->ent, 0xcau) + self->aim_offset);
    return aim_delta(self->ent, target_va, want);
}

static inline int better(Self *self, ds_ptr o_va, s32 dist, s32 best) {
    return dist < best && aim_delta(self->ent, o_va, DS_FIELD_R(u16, self->ent, 0xcau)) < QUARTER_TURN;
}

/*
 * Picks a target for self->ent. First pass: the nearest object in DS_GLOBAL(Mgr, data_0210930c).objs
 * (DS_GLOBAL(Info, data_021027f8).count entries) within NEAR_RADIUS whose yaw from the entity is within a
 * quarter turn of its heading. If none, second pass: the nearest kind 0x400 object in the
 * current slot's list within FAR_RADIUS, same heading test. `dist`/`best` hold squared
 * distances. The result (or 0) goes to func_02031d90. While cooldown is nonzero it
 * counts down; at zero, with a target, func_02062ae4(found ? 10 : 60) == 0 and the yaw to
 * the target within SIXTH_TURN of heading + aim_offset, it calls func_0202fbbc(self,
 * target, -1) and resets cooldown.
 */
void func_02031ab8(ds_ptr self_va) {
    Self *self = (self_va != 0u) ? DS_PTR(Self, self_va) : NULL;
    ds_ptr target = 0u;
    ds_ptr found = 0u;
    u32 i;
    u32 count;
    s32 best = 0x7fffffff;

    count = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29u);
    for (i = 0u; i < count; i++) {
        ds_ptr o_va = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x4cu + i * 4u);
        if (o_va != 0u) {
            s32 dist = 0;
            if (dist_check(self->ent + 0xb0u, o_va + 0xb0u, NEAR_RADIUS, &dist) != 0) {
                if (better(self, o_va, dist, best)) {
                    best = dist;
                    found = o_va;
                }
            }
        }
    }
    if (found != 0u) {
        target = found;
    } else {
        ds_ptr n_va;
        best = 0x7fffffff;
        for (n_va = cur_slot_head(); n_va != 0u; n_va = DS_FIELD_R(ds_ptr, n_va, 4u)) {
            ds_ptr o_va = DS_FIELD_R(ds_ptr, n_va, 0u);
            if (DS_FIELD_R(u16, o_va, 0xcu) == 0x400u) {
                s32 dist = 0;
                if (dist_check(self->ent + 0xb0u, o_va + 0xb0u, FAR_RADIUS, &dist) != 0) {
                    if (better(self, o_va, dist, best)) {
                        best = dist;
                        target = o_va;
                    }
                }
            }
        }
    }
    func_02031d90(self_va, target);
    if (self->cooldown == 0u) {
        if (target == 0u) {
            return;
        }
        if (func_02062ae4((s32)(u16)(found != 0u ? 10u : 60u)) != 0u) {
            return;
        }
        if (aim_err(self, target) >= SIXTH_TURN) {
            return;
        }
        func_0202fbbc(self_va, (s32)target, -1);
        self->cooldown = COOLDOWN_RESET;
    } else {
        self->cooldown--;
    }
}
