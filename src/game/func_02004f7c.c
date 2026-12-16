/* Converted from lsw2-cpp (func_02004f7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "game_protos.h"

/* Ref/Link layout (all links are ds_ptr words inside DS RAM):
 *   Link: [0] first
 *   Ref : [0] owner (Link*), [4] next.first
 */
static inline ds_ptr ref_link(ds_ptr l) {
    if (l != 0) {
        l = l - 4u;
    }
    if (l != 0) {
        l = l + 4u;
    }
    return l;
}

static inline void ref_unlink(ds_ptr r) {
    ds_ptr l = DS_FIELD_R(ds_ptr, r, 0);
    if (l != 0) {
        ds_ptr cur = DS_FIELD_R(ds_ptr, l, 0);
        while (cur != r) {
            l   = cur + 4u;
            cur = DS_FIELD_R(ds_ptr, l, 0);
        }
        DS_FIELD_W(ds_ptr, l, 0, DS_FIELD_R(ds_ptr, r, 4));
    }
}

static inline void ref_attach(ds_ptr r, ds_ptr l) {
    if (l != 0) {
        DS_FIELD_W(ds_ptr, r, 0, l);
        DS_FIELD_W(ds_ptr, r, 4, DS_FIELD_R(ds_ptr, l, 0));
        DS_FIELD_W(ds_ptr, l, 0, r);
    } else {
        DS_FIELD_W(ds_ptr, r, 0, 0);
        DS_FIELD_W(ds_ptr, r, 4, 0);
    }
}

enum {
    NO_ENTRY   = 0xfa,   // Sentinel in the byte table at DS_ADDR(data_020eebbb) and in the u16 at +0x6ee.
    INVALID_ID = 0xffff  // Sentinel for the u16 ids from func_0208dad8 and func_0201ca1c.
};

/* Applies one hit of type `kind` (2-byte entry at DS_ADDR(data_020f0214):
 * amount byte, flags byte) from `other` to `self`. Returns early while self is
 * flagged/immune. Otherwise reports the hit via func_02095ee8, then either
 * calls virtual slot 0x40 with `other` (s16 at +0x6b6 <= amount) or subtracts
 * the amount and runs follow-up calls plus the ref-list update at +0x604.
 * Finally looks up the table byte for self's type at +0x6bb (stride 5) and, if
 * it differs from the u16 at +0x6ee, spawns an effect object and passes the
 * byte to func_020063d4 (or func_02006a50(self, 3) for NO_ENTRY). */
void game_actor_apply_hit(ds_ptr self, ds_ptr other, s32 player, s32 kind) {
    ds_ptr info = DS_ADDR(data_020f0214) + (u32)kind * 2u;
    s32 amount  = (s32)DS_FIELD_R(u8, info, 0);
    u8 next;
    ds_ptr fx;
    u16 sound;
    ds_ptr buf;
    ds_ptr mark;

    if ((DS_FIELD_R(u32, self, 0x8) & 0x802u) != 0) {
        return;
    }
    if (DS_FIELD_R(u16, self, 0xc) == 1 && (DS_FIELD_R(u8, info, 1) & 4u) != 0) {
        if (func_02093fd0((s32)game_world_get_level_id(DS_ADDR(data_0210930c))) != 0x11) {
            amount = 1;
        }
    }
    if (DS_FIELD_R(u8, self, 0x6bb) == 0x37 && self != other) {
        return;
    }
    if (DS_FIELD_R(u8, self, 0x6be) != 0) {
        return;
    }
    if ((DS_FIELD_R(u16, self, 0x1a8) & 0x10u) != 0) {
        return;
    }
    if ((DS_FIELD_R(u32, self, 0x8) & 0x00800800u) != 0) {
        return;
    }
    if (((DS_FIELD_R(u16, self, 0x186) >> 6) & 1u) != 0) {
        return;
    }
    if ((DS_FIELD_R(u32, DS_ADDR(data_02104d90), 0) & 4u) != 0) {
        return;
    }
    if ((game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 1) != 0 || ds_debug_god_mode()) &&
        DS_FIELD_R(u16, self, 0xc) == 1) {
        return;
    }
    if ((DS_FIELD_R(u8, info, 1) & 2u) != 0 &&
        (DS_FIELD_R(u32, self, 0x194) & 0x1000u) != 0) {
        func_02004b78(self, 0x20);
    }
    if (DS_FIELD_R(u8, self, 0x6bb) == 0x54) {
        return;
    }
    if (amount <= 0 && (DS_FIELD_R(u8, info, 1) & 8u) == 0) {
        return;
    }
    if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0), 0x10) != 0) {
        func_02005458(self, other);
    }
    func_02095ee8((s32)DS_ADDR(data_0210786c), (s32)(u8)player,
                  DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self));
    func_0200b938((s32)(self + 0x69cu), 1);

    if (DS_FIELD_R(s16, self, 0x6b6) <= amount) {
        DS_VCALL(self, 0x40u, void (*)(ds_ptr, ds_ptr), self, other);
    } else {
        DS_FIELD_W(s16, self, 0x6b6, (s16)(DS_FIELD_R(s16, self, 0x6b6) - amount));
        if (DS_FIELD_R(s16, self, 0x6b6) <= 2) {
            if (DS_FIELD_R(u8, self, 0x6bb) == 9) {
                if (DS_FIELD_R(u16, self, 0x6ea) != 0x32) {
                    func_020063d4(self, 0x32, 0);
                }
            } else if (DS_FIELD_R(u8, self, 0x6bb) == 0x20) {
                if (DS_FIELD_R(u16, self, 0x6ea) != 0x4b) {
                    func_020063d4(self, 0x4b, 0);
                }
            }
        }
        func_02004800(self);
        if ((DS_FIELD_R(u32, self, 0x8) & 1u) == 1u) {
            ds_ptr tracker = DS_FIELD_R(ds_ptr, self, 0x604);
            if (tracker != 0u) {
                func_0202d5f0(tracker, (s32)self, 3);
                if ((DS_FIELD_R(u16, other, 0xc) & 3u) != 0) {
                    /* ARM: self's slot 0x44 vcall first, then other's, then bl func_0202d7f8. */
                    s32 mine   = DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self);
                    s32 theirs = DS_VCALL(other, 0x44u, s32 (*)(ds_ptr), other);
                    if (func_0202d7f8(self, mine, other, theirs) != 0) {
                        ds_ptr tmp_mark = ds_stack_mark();
                        ds_ptr tmp = ds_stack_alloc(sizeof(ds_ptr) * 2u);
                        ds_ptr l;
                        func_02005428(tmp, other);
                        l = ref_link(DS_FIELD_R(ds_ptr, tmp, 0));
                        ref_unlink(tracker + 0xcu);
                        ref_attach(tracker + 0xcu, l);
                        ref_unlink(tmp);
                        ds_stack_restore(tmp_mark);
                    }
                }
                func_020942c0(self, 0x12c000, 0x7d0, 0, self);
            }
        }
    }

    next = DS_FIELD_R(u8, DS_ADDR(data_020eebbb) +
                          (u32)DS_FIELD_R(u8, self, 0x6bb) * 5u, 0);
    if (next == DS_FIELD_R(u16, self, 0x6ee)) {
        return;
    }
    if (DS_FIELD_R(u8, self, 0x6bb) > 0x47) {
        return;
    }
    if (DS_FIELD_R(u16, self, 0x6ee) == NO_ENTRY) {
        return;
    }
    fx = func_0205e80c(0x1bc, 3, 4);
    if (fx != 0) {
        fx = func_0200ca7c(fx,
                           (s32)DS_FIELD_R(u16, func_0208dad8(DS_FIELD_R(u16, self, 0x6ee)), 4),
                           0, self + 0x8cu);
    }
    sound = DS_FIELD_R(u16, func_0208dad8(DS_FIELD_R(u16, self, 0x6ee)), 6);
    if (sound != INVALID_ID) {
        mark = ds_stack_mark();
        buf = ds_stack_alloc(sizeof(u16) * 6u);
        func_0201c778(buf);
        func_0201c858(buf, 0, sound);
        if (func_0201ca1c(DS_FIELD_R(u16, fx + 0x100u, 0x80)) != INVALID_ID) {
            func_020ab40c((s32)(fx + 0xd8u),
                          func_0201ca1c(DS_FIELD_R(u16, fx + 0x100u, 0x80)));
            func_020ab574(fx + 0xd8u, buf, 1);
        }
        ds_stack_restore(mark);
    }
    if (next != NO_ENTRY) {
        func_020063d4(self, next, 0);
    } else {
        func_02006a50((s32)self, 3);
    }
}
