/* Converted from lsw2-cpp (func_0200f274) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interfaces: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtables stay in the ROM data.

// Six-word box filled by the shape's slot-0x04 virtual. func_020555c4 turns
// words 0/1 and 4/5 into the two cell ranges of the grid it walks.
typedef struct Box {
    s32 v[6];} Box;

// Grid-cell iterator state (func_020555c4 init, func_02055684 done,
// func_02055660 current cell list, func_02055630 advance).
typedef struct Iter {
    s32 w[6];} Iter;

class Obj;
// The shape object hanging off an object at +0x20; fields 4/8/0xc are offset by
// the probe while its bounds are taken and the overlap tests run.
/* Lowered decl-only C++ vtable class Shape to DS_VCALL */

// Pairwise test between two shapes; nonzero means they overlap.

/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

// One entry of a grid cell's object list.
typedef struct Link {
    ds_ptr obj;
    ds_ptr next;} Link;

enum {
    KIND_MASK        = 0x6,      // +0xc flags: object kinds that take part (bit 1 or bit 2)
    KIND_BIT1        = 0x2,
    KIND_BIT2        = 0x4,
    EXCLUDE_FLAGS    = 0x200802, // +0x8 flags that skip the object
    SPECIAL_GROUP    = 1,        // group accepted regardless of the mask table
    SKIPPED_TYPE_MIN = 0x54,     // +0x6bb type range skipped for bit-1 objects
    SKIPPED_TYPE_MAX = 0x63,
    OVERLAP_CODE     = 0xb,      // last argument of reportOverlap
};

// Converts a +0x60..0x68 value into the shape position units (shift left 4,
// computed through a rounded 64-bit Q16 -> Q12 step).
static inline s32 scale(s32 v) {
    return (s32) ((((s64) v << 16) + 0x800) >> 12);
}

// Sweep test: moves this object's shape by the scaled +0x60/+0x64/+0x68 offset,
// collects every object in the grid cells under the moved shape's bounds, and
// calls reportOverlap(self, DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self), 0xb) on each eligible object
// whose shape overlaps it. Each object is visited once per call (query stamp).
// The shape is moved back afterwards.
void func_0200f274(ds_ptr self) {
    s32 dz = scale(DS_FIELD_R(s32, self, 0x68));
    s32 dy = scale(DS_FIELD_R(s32, self, 0x64));
    s32 dx = scale(DS_FIELD_R(s32, self, 0x60));
    Box box;
    Iter it;
    Link *n;
    s32 *zp;
    ds_ptr shape = DS_FIELD_R(ds_ptr, self, 0x20);

    // Temporarily move the shape to the probed position.
    DS_FIELD_R(s32, shape, 4) += dx;
    DS_FIELD_R(s32, shape, 8) += dy;
    DS_FIELD_R(s32, shape, 0xc) += dz;

    zp = box.v;
    do {
        *zp++ = 0;
    } while (zp < box.v + 6);
    DS_VCALL(shape, 0x04u, void (*)(ds_ptr, ds_ptr), shape, &box);
    DS_GLOBAL(s32, data_021019d8)++; // new query stamp
    func_020555c4(&it, DS_ADDR(data_021094ac), &box);
    while (!func_02055684(&it)) {
        for (n = (Link *) func_02055660(&it); n != NULL; n = n->next) {
            ds_ptr o = n->obj;
            void *oshape;
            s32 group;
            u32 kind;
            u32 type;
            if ((DS_FIELD_R(u16, o, 0xc) & KIND_MASK) && !(DS_FIELD_R(u32, o, 8) & EXCLUDE_FLAGS) && o != self &&
                DS_FIELD_R(s32, o, 0x28) != DS_GLOBAL(s32, data_021019d8)) {
                // Group filter: self's group (+0x84) mask must contain o's group.
                group = DS_FIELD_R(s32, o, 0x84);
                if (!(DS_ADDR(data_027e007c)[DS_FIELD_R(s32, self, 0x84)] & (1 << group)) && group != SPECIAL_GROUP) {
                    continue;
                }
                DS_FIELD_W(s32, o, 0x28, data_021019d8); // visited in this query
                oshape                    = DS_FIELD_R(ds_ptr, o, 0x20);
                if (oshape != NULL && DS_FIELD_R(u8, oshape, 0x26) != 0 && func_01ff84bc(shape, oshape) != 0) {
                    kind = DS_FIELD_R(u16, o, 0xc);
                    if (kind & KIND_BIT1) {
                        type = DS_FIELD_R(u8, o, 0x6bb);
                        if (type < SKIPPED_TYPE_MIN || type > SKIPPED_TYPE_MAX) {
                            DS_VCALL(o, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), o, self, DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self), OVERLAP_CODE);
                        }
                    } else if (kind & KIND_BIT2) {
                        DS_VCALL(o, 0x2cu, void (*)(ds_ptr, ds_ptr, s32, s32), o, self, DS_VCALL(self, 0x44u, s32 (*)(ds_ptr), self), OVERLAP_CODE);
                    }
                }
            }
        }
        func_02055630(&it);
    }

    // Restore the shape position.
    DS_FIELD_R(s32, shape, 4) -= dx;
    DS_FIELD_R(s32, shape, 8) -= dy;
    DS_FIELD_R(s32, shape, 0xc) -= dz;
}
