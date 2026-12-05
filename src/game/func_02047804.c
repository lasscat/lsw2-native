/* Converted from lsw2-cpp (func_02047804) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* DS-side layouts (byte offsets from the frozen ARM). All DS addresses are
 * ds_ptr values; fields are reached only through DS_FIELD_*. */
typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Item {
    u8 pad0[0x24];
    Vec3 pos;
    u8 pad30[0x15];
    u8 dirty;
} Item;

typedef struct Anchor {
    u8 pad0[4];
    Vec3 pos;
} Anchor;

typedef struct Owner {
    ds_ptr vtable;
    u8 pad4[0x28];
    ds_ptr items[3];
    u8 pad38[8];
    u8 flag40;
    u8 pad41[0x23];
    s32 timer;
    u8 pad68[0x4c];
    s32 now;
    u8 padb8[0x516];
    u16 buttons;
} Owner;

typedef struct Task {
    u8 pad0[4];
    ds_ptr owner;
    u8 pad8[4];
    u8 flags;
    u8 state;
    u8 pade[2];
    s32 arg10;
    s32 count;
    s32 start;
    ds_ptr slots[2];
    ds_ptr handle;
} Task;

enum {
    STATE_START  = 0x0,
    STATE_HOLD   = 0x1,
    STATE_FINISH = 0x5,
    HOLD_MASK    = 0x2,
    FINISH_MASK  = 0xf0,
    COUNT_LIMIT  = 0x41,
    DONE_FLAG    = 0x1,
    SLOT_COUNT   = 0x2,
};

/* owner.items[n] is the ds_ptr word at Owner+0x2c + n*4. */
static ds_ptr owner_item(ds_ptr o, s32 n) {
    return DS_FIELD_R(ds_ptr, o, 0x2cu + (u32) n * 4u);
}

static s32 vec_ne(ds_ptr a, ds_ptr b) {
    if (DS_FIELD_R(s32, a, 0x24) != DS_FIELD_R(s32, b, 4) ||
        DS_FIELD_R(s32, a, 0x28) != DS_FIELD_R(s32, b, 8) ||
        DS_FIELD_R(s32, a, 0x2c) != DS_FIELD_R(s32, b, 0xc)) {
        return 1;
    }
    return 0;
}

static void vec_set(ds_ptr d, ds_ptr s) {
    if (d != s) {
        DS_FIELD_W(s32, d, 0x24, DS_FIELD_R(s32, s, 4));
        DS_FIELD_W(s32, d, 0x28, DS_FIELD_R(s32, s, 8));
        DS_FIELD_W(s32, d, 0x2c, DS_FIELD_R(s32, s, 0xc));
    }
}

typedef void (*NotifyFn)(ds_ptr self, s32 id, s32 a1, s32 a2, s32 a3);

/* Per-frame state update. The binary dispatches with three compares:
 * state 0 -> START (+0x30), 1 -> HOLD (+0xb0), 5 -> FINISH (+0x19c),
 * anything else branches directly to the shared slot-copy pass (+0x250).
 * No default case is introduced here. */
void func_02047804(ds_ptr self) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr timers = ds_stack_alloc(16u);
    ds_ptr owner = DS_FIELD_R(ds_ptr, self, 0x4);
    u32 i;

    if (DS_FIELD_R(u8, self, 0xd) == STATE_START) {
        ds_ptr handle = func_020b95bc(0x4d, owner);
        DS_FIELD_W(ds_ptr, self, 0x24, handle);
        DS_VCALL(owner, 0x24, NotifyFn, owner, 0x1c, 1, 1, 0);
        DS_FIELD_W(u8, self, 0xd, STATE_HOLD);
        DS_FIELD_W(s32, self, 0x14, 0);
        DS_FIELD_W(s32, self, 0x18, DS_FIELD_R(s32, owner, 0xb4));
        func_02007f24(timers + 12u, 0.4);
        DS_FIELD_W(s32, owner, 0x64, DS_FIELD_R(s32, timers + 12u, 0));
        DS_FIELD_W(u8, owner, 0x40, 0);
        DS_FIELD_W(s32, self, 0x10, 4);
    } else if (DS_FIELD_R(u8, self, 0xd) == STATE_HOLD) {
        s32 count = DS_FIELD_R(s32, self, 0x14);
        if ((DS_FIELD_R(u16, owner, 0x5ce) & HOLD_MASK) != 0 &&
            (u32) count < COUNT_LIMIT) {
            func_02007f24(timers + 8u, 1.2);
            if (DS_FIELD_R(s32, owner, 0xb4) - DS_FIELD_R(s32, self, 0x18)
                >= DS_FIELD_R(s32, timers + 8u, 0)) {
                func_02007f24(timers + 4u, 0.115);
                DS_FIELD_W(s32, owner, 0x64, DS_FIELD_R(s32, timers + 4u, 0));
            } else {
                func_02007f24(timers, 0.4);
                DS_FIELD_W(s32, owner, 0x64, DS_FIELD_R(s32, timers, 0));
            }
        } else {
            DS_FIELD_W(s32, owner, 0x64, 0);
        }
        if (DS_FIELD_R(s32, owner, 0x64) <= 0) {
            DS_FIELD_W(u8, self, 0xd, STATE_FINISH);
            DS_VCALL(owner, 0x24, NotifyFn, owner, 4, 0, 1, 0);
        }
        func_02047b94(self, 1);
        func_02047b08(self);
        DS_FIELD_W(s32, self, 0x14, DS_FIELD_R(s32, self, 0x14) + 1);
    } else if (DS_FIELD_R(u8, self, 0xd) == STATE_FINISH) {
        ds_ptr finish_owner;
        func_02047b94(self, 1);
        finish_owner = DS_FIELD_R(ds_ptr, self, 0x4);
        if (DS_FIELD_R(u8, finish_owner, 0x40) != 0) {
            if ((DS_FIELD_R(u16, finish_owner, 0x5ce) & FINISH_MASK) != 0) {
                DS_VCALL(finish_owner, 0x24, NotifyFn,
                         finish_owner, 0xb, 0, 1, 0);
            } else {
                DS_VCALL(finish_owner, 0x24, NotifyFn,
                         finish_owner, 9, 0, 1, 0);
            }
            /* +0x1fc..+0x230: the ARM compares each slot with zero and both
             * taken branches skip the two release calls, leaving only the
             * zero store. Keep the calls here in the same order as the ARM. */
            for (i = 0; i < SLOT_COUNT; i++) {
                ds_ptr slot = DS_FIELD_R(ds_ptr, self, 0x1cu + (u32) i * 4u);
                if (slot != 0) {
                    /* ARM: bne +0x228 */
                } else if (slot == 0) {
                    /* ARM: beq +0x220 */
                    DS_FIELD_W(ds_ptr, self, 0x1cu + (u32) i * 4u, 0);
                } else {
                    /* ARM dead path at +0x210/+0x21c */
                    func_020bc190(slot);
                    func_0205e84c((s32) slot);
                    DS_FIELD_W(ds_ptr, self, 0x1cu + (u32) i * 4u, 0);
                }
            }
            DS_FIELD_W(u8, self, 0xc,
                       (u8) (DS_FIELD_R(u8, self, 0xc) | DONE_FLAG));
            ds_stack_restore(mark);
            return;
        }
        func_02047b08(self);
    }

    /* Shared slot-copy pass (+0x250): for each non-null slot whose position
     * differs from owner.items[i+1], copy it and set the dirty byte at +0x45. */
    for (i = 0; i < SLOT_COUNT; i++) {
        ds_ptr item = DS_FIELD_R(ds_ptr, self, 0x1cu + (u32) i * 4u);
        if (item != 0) {
            ds_ptr cur_owner = DS_FIELD_R(ds_ptr, self, 0x4);
            ds_ptr anchor = owner_item(cur_owner, (s32) i + 1);
            if (vec_ne(item, anchor) != 0) {
                vec_set(item, anchor);
                DS_FIELD_W(u8, item, 0x45, 1);
            }
        }
    }
    ds_stack_restore(mark);
}
