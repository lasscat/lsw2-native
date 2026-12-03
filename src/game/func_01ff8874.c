/* Converted from lsw2-cpp (func_01ff8874) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Query region filled by the shape's slot 0x04 virtual and handed to the
// cell iterator (six words, zeroed before the call).
typedef struct Box {
    s32 v[6];} Box;

// Cell iterator state used by func_020555c4/02055630/02055660/02055684.
typedef struct Iter {
    s32 w[6];} Iter;

// Argument block passed to the per-object callbacks: the partner object.
typedef struct Hit {
    ds_ptr obj;
    s32 pad;} Hit;

// Singly linked object list node.
typedef struct Link {
    ds_ptr obj;
    ds_ptr next;} Link;

typedef void (*HitFn)(void *self, Hit *hit);

// One 0x38-byte entry of the global table; word 1 is its object list.
typedef struct Slot {
    s32 unk0;
    ds_ptr head;
    u8 pad[0x30];} Slot;

enum {
    QUERY_FLAGS_REQUIRED = 0x100000, // obj+8: object must have this bit
    FLAGS_EXCLUDED       = 0x200002,       // obj+8: any of these bits skips the object
    OTHER_FLAGS_ANY      = 0x100004,      // obj+8: partner needs one of these bits
};

/* Lowered decl-only C++ vtable class Shape to DS_VCALL */

// For every object in the current table entry's list (index DS_GLOBAL(s32, data_027e02a4))
// whose flags qualify and whose shape (+0x24) is present and enabled (+0x26):
// fill a Box through the shape, bump the global visit stamp (DS_GLOBAL(s32, data_021019d8))
// and walk every partner object returned by the cell iterator for that box.
// Each partner is visited once per query (its +0x28 takes the stamp). The
// partner's +0x24 part is tested against the query shape (func_01ff84bc)
// when the mask table DS_ADDR(data_027e0174)[obj type] has the partner's type bit
// (+0x84), and then the query's +0x1c callback gets the partner. The
// partner's +0x20 part, when it passes func_01ff84bc, fires the query's
// +0x18 callback (mask DS_ADDR(SDK_AUTOLOAD_DTCM_START)[obj type]) and the partner's
// +0x14 callback with the query object (mask DS_ADDR(data_027e00f8)[partner type]).
// The final stamp is written back to DS_GLOBAL(s32, data_021019d8).
void func_01ff8874(void) {
    Hit pair_hit;
    Hit hit;
    Box box;
    Iter it;
    s32 stamp;
    Link *link;
    Link *node;
    void *obj;
    ds_ptr shape;
    void *other;
    void *part;
    s32 *zp;

    {
        Slot *slot = DS_ADDR(data_02101a64)[DS_GLOBAL(s32, data_027e02a4)];
        link       = slot->head;
    }
    stamp = DS_GLOBAL(s32, data_021019d8);
    while (link != NULL) {
        obj  = link->obj;
        link = link->next;
        if (!(DS_FIELD_R(s32, obj, 8) & QUERY_FLAGS_REQUIRED) || (DS_FIELD_R(u32, obj, 8) & FLAGS_EXCLUDED)) {
            continue;
        }
        shape = DS_FIELD_R(ds_ptr, obj, 0x24);
        if (shape == NULL || DS_FIELD_R(u8, shape, 0x26) == 0) {
            continue;
        }
        zp = box.v;
        do {
            *zp++ = 0;
        } while (zp < box.v + 6);
        DS_VCALL(shape, 0x04u, void (*)(ds_ptr, ds_ptr), shape, &box);
        stamp++;
        func_020555c4(&it, DS_ADDR(data_021094ac), &box);
        while (!func_02055684(&it)) {
            for (node = (Link *) func_02055660(&it); node != NULL; node = node->next) {
                other = node->obj;
                if (!(DS_FIELD_R(u32, other, 8) & OTHER_FLAGS_ANY)) {
                    continue;
                }
                if (DS_FIELD_R(u32, other, 8) & FLAGS_EXCLUDED) {
                    continue;
                }
                if (obj == other || DS_FIELD_R(s32, other, 0x28) == stamp) {
                    continue;
                }
                DS_FIELD_W(s32, other, 0x28, stamp);
                part                          = DS_FIELD_R(ds_ptr, other, 0x24);
                if (part != NULL && DS_FIELD_R(u8, part, 0x26) != 0 &&
                    (DS_ADDR(data_027e0174)[DS_FIELD_R(s32, obj, 0x84)] & (1 << DS_FIELD_R(s32, other, 0x84))) &&
                    func_01ff84bc(shape, part) != 0) {
                    hit.obj = other;
                    DS_FIELD_R(HitFn, obj, 0x1c)(obj, &hit);
                }
                part = DS_FIELD_R(ds_ptr, other, 0x20);
                if (part != NULL && DS_FIELD_R(u8, part, 0x26) != 0 && func_01ff84bc(shape, part) != 0) {
                    if (DS_ADDR(SDK_AUTOLOAD_DTCM_START)[DS_FIELD_R(s32, obj, 0x84)] & (1 << DS_FIELD_R(s32, other, 0x84))) {
                        pair_hit.obj = other;
                        DS_FIELD_R(HitFn, obj, 0x18)(obj, &pair_hit);
                    }
                    if (DS_ADDR(data_027e00f8)[DS_FIELD_R(s32, other, 0x84)] & (1 << DS_FIELD_R(s32, obj, 0x84))) {
                        pair_hit.obj = obj;
                        DS_FIELD_R(HitFn, other, 0x14)(other, &pair_hit);
                    }
                }
            }
            func_02055630(&it);
        }
    }
    DS_GLOBAL(s32, data_021019d8) = stamp;
}
