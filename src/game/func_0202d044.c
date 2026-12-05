/* Converted from lsw2-cpp (func_0202d044) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Byte offsets recovered from the ARM load/store widths. */
#define TRACKER_DONE   0x0u
#define TRACKER_LEVEL  0x2u
#define TRACKER_VAL    0x4u
#define TRACKER_REF    0xcu   /* Ref sits at Tracker+0xc */
#define REF_OWNER      0x0u   /* ds_ptr word */
#define REF_NEXT       0x4u   /* Link.first ds_ptr word */
#define TARGET_KIND    0xcu   /* u16 half */
#define TARGET_COUNT   0x6c0u /* u8 byte */
#define ENTRY_OBJ      0x0u
#define ENTRY_DIST     0x4u
#define COUNTER_OFF    0x34u

enum {
    MAX_CANDIDATES  = 15,
    LEVEL_THRESHOLD = 3,
    KIND_MATCH      = 1,
};

/* A Link sits 4 bytes into its owning Target (ARM: +/- 4 round trip). */
static inline ds_ptr link_target(ds_ptr l) {
    return (l != 0u) ? l - 0x4u : 0u;
}

static inline ds_ptr target_link(ds_ptr t) {
    return (t != 0u) ? t + 0x4u : 0u;
}

static inline void ref_unlink(ds_ptr r) {
    ds_ptr l = DS_FIELD_R(u32, r, REF_OWNER);
    if (l != 0u) {
        ds_ptr cur = DS_FIELD_R(u32, l, 0x0u);
        while (cur != r) {
            l   = cur + 0x4u;               /* &cur->next */
            cur = DS_FIELD_R(u32, cur, REF_NEXT);
        }
        DS_FIELD_W(u32, l, 0x0u, DS_FIELD_R(u32, r, REF_NEXT));
    }
}

static inline void ref_attach(ds_ptr r, ds_ptr l) {
    if (l != 0u) {
        DS_FIELD_W(u32, r, REF_OWNER, l);
        DS_FIELD_W(u32, r, REF_NEXT, DS_FIELD_R(u32, l, 0x0u));
        DS_FIELD_W(u32, l, 0x0u, r);
    } else {
        DS_FIELD_W(u32, r, REF_OWNER, 0u);
        DS_FIELD_W(u32, r, REF_NEXT, 0u);
    }
}

static inline void ref_set(ds_ptr r, ds_ptr l) {
    ref_unlink(r);
    ref_attach(r, l);
}

void func_0202d044(ds_ptr self_va, ds_ptr info_va) {
    ds_ptr mark;
    ds_ptr frame;
    ds_ptr tmp;
    ds_ptr found;
    ds_ptr self;
    ds_ptr info;
    ds_ptr self_ref;
    ds_ptr p;
    ds_ptr target;
    ds_ptr owner_target;
    u32 n;

    mark    = ds_stack_mark();
    frame   = ds_stack_alloc(0x80);
    tmp     = frame;         /* ARM sp+0: Ref tmp (8 bytes) */
    found   = frame + 0x8;   /* ARM sp+8: Entry found[15] (120 bytes) */
    self    = self_va;
    info    = info_va;
    self_ref = self + TRACKER_REF;

    if (DS_FIELD_R(u8, self, TRACKER_DONE) != 0) {
        ds_stack_restore(mark);
        return;
    }

    p = found;
    do {
        DS_FIELD_W(u32, p, ENTRY_OBJ, 0u);
        DS_FIELD_W(s32, p, ENTRY_DIST, 0);
        p += 0x8u;
    } while (p < found + (u32)MAX_CANDIDATES * 8u);

    n = func_0202d2bc(self, info, found, (u32)MAX_CANDIDATES);
    target = func_0202d444(self, info, found, n);
    if (target != 0u) {
        if (func_0202cf34(self, info, target) != 0) {
            func_02005428(tmp, target);
            ref_set(self_ref, target_link(link_target(DS_FIELD_R(u32, tmp, REF_OWNER))));
            ref_unlink(tmp);
            DS_FIELD_W(u8, target, TARGET_COUNT,
                       (u8)(DS_FIELD_R(u8, target, TARGET_COUNT) + 1u));
        }
    } else {
        owner_target = link_target(DS_FIELD_R(u32, self_ref, REF_OWNER));
        if (owner_target != 0u && func_0202cf34(self, info, owner_target) != 0) {
            DS_FIELD_W(u8, owner_target, TARGET_COUNT,
                       (u8)(DS_FIELD_R(u8, owner_target, TARGET_COUNT) + 1u));
        } else {
            ref_set(self_ref, target_link(0));
            DS_FIELD_W(u16, self, TRACKER_VAL, 0u);
        }
    }

    func_0202d560(self, info);
    if (DS_FIELD_R(u8, self, TRACKER_LEVEL) >= (u8)LEVEL_THRESHOLD) {
        if (DS_FIELD_R(u16, info, TARGET_KIND) != (u16)KIND_MATCH) {
            owner_target = link_target(DS_FIELD_R(u32, self_ref, REF_OWNER));
            if (owner_target == 0u) {
                ds_stack_restore(mark);
                return;
            }
            if (DS_FIELD_R(u16, owner_target, TARGET_KIND) != (u16)KIND_MATCH) {
                ds_stack_restore(mark);
                return;
            }
        }
        DS_FIELD_W(s32, DS_ADDR(data_027e0bd0), COUNTER_OFF,
                   DS_FIELD_R(s32, DS_ADDR(data_027e0bd0), COUNTER_OFF) + 1);
    }

    ds_stack_restore(mark);
}
