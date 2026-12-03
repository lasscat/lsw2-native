/* Converted from lsw2-cpp (func_0202052c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    s32 x, y, z;} Vec;

static inline int vec_ne(const Vec *a, const Vec *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void vec_set(Vec *d, const Vec *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_sub(Vec *o, const Vec *a, const Vec *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    o->x  = x;
    o->y  = y;
    o->z  = z;
}

static inline int is_set(const void *p) {
    int r = 0;
    if (p != 0) {
        r = 1;
    }
    return r;
}

enum {
    FLAG_SKIP_STATE_MACHINE = 0x800, // Bit in +0x194: update only, no states.
    ACTION_CODE             = 0x56,  // First argument of every slot 0x24 call.
    TIMER_RELOAD            = 0x78,  // Countdown value restored after a toggle.
};

// Per-tick update of a two-object pair (owner and the object at +0x224,
// which shares the +0x1be halfword layout).
//  - Unless FLAG_SKIP_STATE_MACHINE is set, step a state byte at +0x1bc:
//    states 0 and 1 count +0x1be down and, once it has run out, flip to
//    the other state, issue the slot 0x24 action (last argument 0 or 1)
//    and reload the countdown; states 3 and 4 watch the partner's +0x1be
//    against the copy cached at +0x218 and move between states 3 and 4.
//  - Run the common update func_02012744 with the forwarded argument.
//  - Then sync the partner: with an object at +0x3c, store (that object's
//    vector at +4 minus the partner's +0xb0 vector) into the partner's
//    +0x60 vector; without it, copy the owner's +0xb0 vector into the
//    partner's +0xb0 and set the partner's +0xd1 byte when it changed.
void func_0202052c(ds_ptr obj, s32 a1, ...) {
    u8 *partner;
    u8 *anchor;
    u32 has_anchor;
    if (DS_FIELD_R(u32, obj, 0x194) & FLAG_SKIP_STATE_MACHINE) {
        func_02012744(obj, a1);
        return;
    }
    switch (DS_FIELD_R(u8, obj, 0x1bc)) {
        case 0: {
            s16 timer                    = DS_FIELD_R(s16, obj, 0x1be);
            DS_FIELD_W(s16, obj, 0x1be, timer - 1);
            if (timer > 0) {
                break;
            }
            DS_FIELD_W(u8, obj, 0x1bc, 1);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, ACTION_CODE, 0, 1, 0);
            DS_FIELD_W(s16, obj, 0x1be, TIMER_RELOAD);
            break;
        }
        case 1: {
            s16 timer                    = DS_FIELD_R(s16, obj, 0x1be);
            DS_FIELD_W(s16, obj, 0x1be, timer - 1);
            if (timer > 0) {
                break;
            }
            DS_FIELD_W(u8, obj, 0x1bc, 0);
            DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, ACTION_CODE, 0, 1, 1);
            DS_FIELD_W(s16, obj, 0x1be, TIMER_RELOAD);
            break;
        }
        case 3:
            if (DS_FIELD_R(s32, obj, 0x218) != DS_FIELD_R(s16, DS_FIELD_R(ds_ptr, obj, 0x224), 0x1be)) {
                if (DS_FIELD_R(s32, obj, 0x218) == 0xf) {
                    DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, ACTION_CODE, 0, 1, 0);
                    DS_FIELD_W(u8, obj, 0x1bc, 4);
                }
                DS_FIELD_W(s32, obj, 0x218, DS_FIELD_R(s16, DS_FIELD_R(ds_ptr, obj, 0x224), 0x1be));
            } else {
                DS_FIELD_W(s32, obj, 0x21c, 0);
                DS_FIELD_W(s16, DS_FIELD_R(ds_ptr, obj, 0x224), 0x1be, 0);
                DS_FIELD_W(s32, obj, 0x218, 0);
            }
            break;
        case 4:
            if (DS_FIELD_R(s32, obj, 0x218) != DS_FIELD_R(s16, DS_FIELD_R(ds_ptr, obj, 0x224), 0x1be)) {
                DS_FIELD_W(s32, obj, 0x218, DS_FIELD_R(s16, DS_FIELD_R(ds_ptr, obj, 0x224), 0x1be));
            } else {
                DS_FIELD_W(s32, obj, 0x21c, 0);
                DS_FIELD_W(s16, DS_FIELD_R(ds_ptr, obj, 0x224), 0x1be, 0);
                DS_FIELD_W(s32, obj, 0x218, 0);
                DS_VCALL(obj, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), obj, ACTION_CODE, 0, 1, 1);
                DS_FIELD_W(u8, obj, 0x1bc, 3);
            }
            break;
        case 2:
        case 5:
        case 6:
        case 7:
            break;
    }
    func_02012744(obj, a1);
    partner = DS_FIELD_R(ds_ptr, obj, 0x224);
    if (partner == 0) {
        return;
    }
    anchor     = DS_FIELD_R(ds_ptr, obj, 0x3c);
    has_anchor = anchor != 0;
    if (has_anchor) {
        Vec t;
        vec_sub(&t, (Vec *) (anchor + 4), (Vec *) (partner + 0xb0));
        vec_set((Vec *) (DS_FIELD_R(ds_ptr, obj, 0x224) + 0x60), &t);
    } else {
        Vec *src = (Vec *) (obj + 0xb0);
        if (vec_ne((Vec *) (partner + 0xb0), src)) {
            vec_set((Vec *) (partner + 0xb0), src);
            DS_FIELD_W(u8, partner, 0xd1, 1);
        }
    }
}
