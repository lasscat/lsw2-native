/* Converted from lsw2-cpp (func_0202118c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered C++ structs/methods to C11: all objects live in DS memory and are
 * reached through ds_ptr + DS_FIELD_* at the exact ARM byte offsets. */

enum {
    PROXIMITY_RADIUS = 0x1E000,
    STATUS_MASK      = 0x802
};

typedef void (*FnSlot24)(ds_ptr, s32, s32, s32, s32);

/* [self+0x1D0] is a pointer to the previous link's head slot; the owning
 * object starts four bytes before it (ARM: subne r0, head, #4). */
static inline ds_ptr link_owner(ds_ptr self) {
    ds_ptr head = DS_FIELD_R(ds_ptr, self, 0x1D0);

    return head != 0 ? head - 4 : 0;
}

static inline u32 flag_bit1(ds_ptr e) {
    return ((u32)DS_FIELD_R(u16, e + 0x100, 0x4E) << 30) >> 31;
}

/* Per-frame update for an object driven by a small state machine in byte 0x1bc.
 * Every path ends in the shared update tail func_02010384 with the argument. */
void func_0202118c(ds_ptr self, s32 arg) {
    ds_ptr mark;
    ds_ptr vec_va;
    ds_ptr owner;
    ds_ptr marker;
    ds_ptr player;
    ds_ptr players;
    s32 i;
    s32 r;
    u8 count;
    u8 anim2;
    u8 state;

    mark   = ds_stack_mark();
    vec_va = ds_stack_alloc(sizeof(s32) * 3);

    state = DS_FIELD_R(u8, self, 0x1BC);
    if (state != 0) {
        owner = link_owner(self);
        if (owner != 0 && (DS_FIELD_R(u32, owner, 8) & STATUS_MASK)) {
            /* Unlink self (frozen ARM 0x02021204..0x02021240):
             * r1 = [self+0x1D0]; walk prev until cur == self+0x1D0,
             * then cur->next = [self+0x1D4]; clear both head fields. */
            ds_ptr head = DS_FIELD_R(ds_ptr, self, 0x1D0);
            ds_ptr p;
            ds_ptr cur;

            if (head != 0) {
                p   = head;
                cur = DS_FIELD_R(ds_ptr, p, 0);
                if (cur != self + 0x1D0) {
                    do {
                        p   = cur + 4;
                        cur = DS_FIELD_R(ds_ptr, cur, 4);
                    } while (cur != self + 0x1D0);
                }
                DS_FIELD_W(ds_ptr, p, 0, DS_FIELD_R(ds_ptr, self, 0x1D4));
            }
            DS_FIELD_W(ds_ptr, self, 0x1D0, 0);
            DS_FIELD_W(ds_ptr, self, 0x1D4, 0);
        }
    }

    switch (state) {
        case 0:
            count   = DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x29);
            players = DS_ADDR(data_0210930c);
            for (i = 0; (u32)i < count; i++) {
                player = DS_FIELD_R(ds_ptr, players, (u32)i * 4 + 0x4C);
                if (player != 0) {
                    DS_FIELD_W(s32, vec_va, 0, DS_FIELD_R(s32, player, 0xB0));
                    DS_FIELD_W(s32, vec_va, 4, DS_FIELD_R(s32, player, 0xB4));
                    DS_FIELD_W(s32, vec_va, 8, DS_FIELD_R(s32, player, 0xB8));
                    r      = func_0201eec4(self + 0xB0, vec_va, PROXIMITY_RADIUS);
                    marker = DS_FIELD_R(ds_ptr, self, 0x218);
                    if (marker != 0) {
                        DS_FIELD_W(u8, marker, 0x39C, r != 0 ? 1 : 0);
                    }
                }
            }
            break;
        case 1:
            marker = DS_FIELD_R(ds_ptr, self, 0x218);
            DS_FIELD_W(u8, marker, 0x39C, 0);
            DS_VCALL(self, 0x24, FnSlot24, self, 0x56, 0, 0, 1);
            owner = link_owner(self);
            if (owner != 0) {
                DS_VCALL(owner, 0x24, FnSlot24, owner, 0x53, 0, 0, 1);
            }
            DS_FIELD_W(u8, self, 0x1BC, 2);
            DS_FIELD_W(u8, self, 0x216, 1);
            break;
        case 2:
            if (flag_bit1(self) == 1) {
                owner = link_owner(self);
                if (owner != 0) {
                    if (func_0200c8c4((s32)owner, 2) != 0x1B8) {
                        s32 anim = 0xE1;

                        if (DS_FIELD_R(u16, owner, 0x6E8) == 0x17) {
                            anim = 0xE2;
                        }
                        func_020063d4(owner, (u16)anim, 0);
                    } else {
                        anim2 = DS_FIELD_R(u8, DS_ADDR(data_020eebbb),
                                           (u32)DS_FIELD_R(u8, owner, 0x6BB) * 5);
                        if (anim2 != 0xFA) {
                            func_020063d4(owner, anim2, 0);
                        } else {
                            func_02006a50((s32)owner, 3);
                        }
                    }
                }
                DS_VCALL(self, 0x24, FnSlot24, self, 0x56, 0, 0, 1);
                DS_FIELD_W(u8, self, 0x1BC, 4);
            }
            owner = link_owner(self);
            if (owner != 0 && flag_bit1(owner) == 1) {
                DS_VCALL(owner, 0x24, FnSlot24, owner, 0, 1, 1, 0);
            }
            break;
        case 4:
            if (flag_bit1(self) == 1) {
                DS_VCALL(self, 0x24, FnSlot24, self, 0, 1, 1, 0);
                DS_FIELD_W(u8, self, 0x1BC, 0);
                /* Unlink self (frozen ARM 0x02021528..0x02021564). */
                {
                    ds_ptr head = DS_FIELD_R(ds_ptr, self, 0x1D0);
                    ds_ptr p;
                    ds_ptr cur;

                    if (head != 0) {
                        p   = head;
                        cur = DS_FIELD_R(ds_ptr, p, 0);
                        if (cur != self + 0x1D0) {
                            do {
                                p   = cur + 4;
                                cur = DS_FIELD_R(ds_ptr, cur, 4);
                            } while (cur != self + 0x1D0);
                        }
                        DS_FIELD_W(ds_ptr, p, 0, DS_FIELD_R(ds_ptr, self, 0x1D4));
                    }
                    DS_FIELD_W(ds_ptr, self, 0x1D0, 0);
                    DS_FIELD_W(ds_ptr, self, 0x1D4, 0);
                }
                DS_FIELD_W(u8, self, 0x216, 0);
            }
            break;
        default:
            break;
    }
    func_02010384(self, arg);
    ds_stack_restore(mark);
}
