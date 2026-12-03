/* Converted from lsw2-cpp (func_02004f7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Obj4F7C to DS_VCALL */

typedef struct {
    u16 unused : 6;
    u16 frozen : 1;} Flags186;

typedef struct Ref Ref;
typedef struct Link {
    ds_ptr first;} Link;
typedef struct Ref {
    ds_ptr owner;
    Link next;} Ref;

typedef struct {
    s32 v;} DistLimit;

typedef struct {
    u8 amount;
    u8 flags;} HitInfo;

static inline Link *ref_link(Link *l) {
    if (l != 0) {
        l = (Link *) ((u8 *) l - 4);
    }
    if (l != 0) {
        l = (Link *) ((u8 *) l + 4);
    }
    return l;
}

static inline void ref_unlink(Ref *r) {
    Ref *cur;
    Link *l = r->owner;
    if (l != 0) {
        cur = l->first;
        while (cur != r) {
            l   = &cur->next;
            cur = l->first;
        }
        l->first = r->next.first;
    }
}

static inline void ref_attach(Ref *r, Link *l) {
    if (l != 0) {
        r->owner      = l;
        r->next.first = l->first;
        l->first      = r;
    } else {
        r->owner      = 0;
        r->next.first = 0;
    }
}

enum {
    NO_ENTRY   = 0xfa,   // Sentinel in the u8 table at DS_ADDR(data_020eebbb) and in the u16 at +0x6ee.
    INVALID_ID = 0xffff, // Sentinel for the u16 ids from func_0208dad8 and func_0201ca1c.
};

// Applies one hit of type `kind` (entry in DS_ADDR(data_020f0214): amount, flags) from
// `other` to `self`. Returns early while self is flagged/immune. Otherwise it
// reports the hit via func_02095ee8 (player index, self's slot-0x44 value),
// then either calls virtual slot 0x40 with `other` (s16 at +0x6b6 <= amount)
// or subtracts the amount from that counter, with follow-up calls when it
// drops to 2 or less and an update of the object at +0x604. Finally, looks up the
// table byte for self's type at +0x6bb (stride 5) and, if it differs from the
// u16 at +0x6ee, spawns an effect object and passes the byte to func_020063d4
// (or calls func_02006a50(self, 3) for NO_ENTRY).
void func_02004f7c(ds_ptr self, ds_ptr other, s32 player, s32 kind) {
    HitInfo *info = DS_ADDR(data_020f0214)[kind];
    s32 amount    = info->amount;
    u8 next;
    void *fx;
    u16 sound;
    u16 buf[6];

    if (DS_FIELD_R(u32, self, 0x8) & 0x802) {
        return;
    }
    if (DS_FIELD_R(u16, self, 0xc) == 1 && (info->flags & 4)) {
        if (func_02093fd0(func_020917b4(DS_ADDR(data_0210930c))) != 0x11) {
            amount = 1;
        }
    }
    if (DS_FIELD_R(u8, self, 0x6bb) == 0x37 && self != other) {
        return;
    }
    if (DS_FIELD_R(u8, self, 0x6be) != 0) {
        return;
    }
    if (DS_FIELD_R(u16, self, 0x1a8) & 0x10) {
        return;
    }
    if (DS_FIELD_R(u32, self, 0x8) & 0x800800) {
        return;
    }
    if (DS_FIELD_R(Flags186, self, 0x186).frozen) {
        return;
    }
    if (DS_GLOBAL(u32, data_02104d90) & 4) {
        return;
    }
    if (func_020867ec(DS_ADDR(data_02104d90), 1) != 0 && DS_FIELD_R(u16, self, 0xc) == 1) {
        return;
    }
    if ((info->flags & 2) && (DS_FIELD_R(u32, self, 0x194) & 0x1000)) {
        func_02004b78(self, 0x20);
    }
    if (DS_FIELD_R(u8, self, 0x6bb) == 0x54) {
        return;
    }
    if (amount <= 0 && !(info->flags & 8)) {
        return;
    }
    if (DS_FIELD_R(s32, DS_FIELD_R(ds_ptr, DS_ADDR(data_02106d90), 0xad0), 0x10) != 0) {
        func_02005458(self, other);
    }
    func_02095ee8(DS_ADDR(data_0210786c), (u8) player, DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self));
    func_0200b938(self + 0x69c, 1);

    if (DS_FIELD_R(s16, self, 0x6b6) <= amount) {
        DS_VCALL(self, 0x40u, void (*)(ds_ptr, ds_ptr), self, other);
    } else {
        DS_FIELD_R(s16, self, 0x6b6) -= amount;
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
        if ((DS_FIELD_R(u32, self, 0x8) & 1) == 1) {
            u8 *tracker = DS_FIELD_R(ds_ptr, self, 0x604);
            DistLimit lim;
            if (tracker != 0) {
                func_0202d5f0(tracker, self, 3);
                if (DS_FIELD_R(u16, other, 0xc) & 3) {
                    s32 mine = DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self);
                    if (func_0202d7f8(self, mine, other, DS_VCALL(other, 0x44u, s32 (*)(ds_ptr), other)) != 0) {
                        Ref tmp;
                        Link *l;
                        func_02005428(&tmp, other);
                        l = ref_link(tmp.owner);
                        ref_unlink((Ref *) (tracker + 0xc));
                        ref_attach((Ref *) (tracker + 0xc), l);
                        ref_unlink(&tmp);
                    }
                }
                lim.v = 0x12c000;
                func_020942c0(self, lim, (void *) 0x7d0, 0, self);
            }
        }
    }

    next = DS_ADDR(data_020eebbb)[DS_FIELD_R(u8, self, 0x6bb) * 5];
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
        fx = func_0200ca7c(fx, DS_FIELD_R(u16, func_0208dad8(DS_FIELD_R(u16, self, 0x6ee)), 4), 0, self + 0x8c);
    }
    sound = DS_FIELD_R(u16, func_0208dad8(DS_FIELD_R(u16, self, 0x6ee)), 6);
    if (sound != INVALID_ID) {
        func_0201c778(buf);
        func_0201c858(buf, 0, sound);
        if (func_0201ca1c(DS_FIELD_R(u16, fx, 0x180)) != INVALID_ID) {
            func_020ab40c((u8 *) fx + 0xd8, func_0201ca1c(DS_FIELD_R(u16, fx, 0x180)));
            func_020ab574((u8 *) fx + 0xd8, buf, 1);
        }
    }
    if (next != NO_ENTRY) {
        func_020063d4(self, next, 0);
    } else {
        func_02006a50(self, 3);
    }
}
