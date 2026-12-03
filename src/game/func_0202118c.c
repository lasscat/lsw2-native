/* Converted from lsw2-cpp (func_0202118c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Link {
    ds_ptr head;
    ds_ptr next;} Link;

typedef struct {
    s32 x, y, z;} Vec3;

typedef struct {
    s32 v;} UnkVal;

typedef struct {
    u8 pad[0x39c];
    u8 b39c;} Marker;

// Partial interface: unknown virtuals keep their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
typedef struct Entity {
    ds_ptr vtable;
    u8 pad04[4];
    u32 flags;
    u8 pad0c[0xa4];
    Vec3 pos;
    u8 padbc[0x92];
    u16 h14e;
    u8 pad150[0x6c];
    u8 b1bc;
    u8 pad1bd[0x13];
    Link link;
    u8 pad1d8[0x3e];
    u8 b216;
    u8 pad217;
    ds_ptr marker;} Entity;

typedef struct {
    u8 pad[0x29];
    u8 count;} Game;

typedef struct {
    u8 pad[0x4c];
    ds_ptr players[1];} PlayerTable;

enum {
    PROXIMITY_RADIUS = 0x1e000, // radius handed to the XZ distance test func_0201eec4
    STATUS_MASK      = 0x802,   // bits tested in the linked object's word 0x08 (as in func_0201e95c)
;
static inline ds_ptr link_owner(ds_ptr self) {
    Link **h = self->link.head;
    ds_ptr o = (ds_ptr)h;
    if (h != 0) {
        o = (ds_ptr) ((u8 *) h - 4);
    }
    return o;
}

typedef struct Owner {
    u32 f0;
    ds_ptr head;} Owner;

static inline void link_set(Link *l, Owner *owner) {
    Link *cur;
    Link **new_head;
    Link **p;

    new_head = (Link **) (owner ? (void *) &owner->head : (void *) 0);
    if (l->head != 0) {
        p   = *(Link ***) l; // FAKE: same-field read through a cast so the walk reloads the head (the test reuses the caller's load)
        cur = *p;
        if (cur != l) {
            do {
                p   = &cur->next;
                cur = cur->next;
            } while (cur != l);
        }
        *p = l->next;
    }
    if (new_head != 0) {
        l->head   = new_head;
        l->next   = *new_head;
        *new_head = l;
    } else {
        l->head = 0;
        l->next = 0;
    }
}

static inline u32 flag_bit1(ds_ptr e) {
    return ((u32) e->h14e << 30) >> 31;
}

// Per-frame update for an object driven by a small state machine in byte 0x1bc
// (states 0, 1, 2 and 4 handled). Every path ends in the shared update tail
// func_02010384 with the forwarded argument.
//  - any nonzero state: if the object linked at 0x1d0 has a STATUS_MASK bit set
//    in word 0x08, unlink from it.
//  - state 0: for each entry of the object table (count at DS_GLOBAL(Game, data_021027f8)+0x29,
//    entries at DS_GLOBAL(PlayerTable, data_0210930c)+0x4c), set byte 0x39c of the object at 0x218 to 1
//    if the entry's position (+0xb0) lies within PROXIMITY_RADIUS of ours in the
//    XZ plane (func_0201eec4 compares squared x/z distance with radius squared),
//    else to 0.
//  - state 1: clear that byte, fire virtual slot 0x24 with 0x56 on ourselves and
//    with 0x53 on the linked object, go to state 2 and set byte 0x216.
//  - state 2: when bit 1 of halfword 0x14e is set, call func_020063d4 (id
//    0xe1/0xe2, or a byte from DS_ADDR(data_020eebbb)) or func_02006a50 on the linked
//    object, chosen by func_0200c8c4; fire slot 0x24 with 0x56 and go to state 4;
//    then,
//    if the linked object's bit 1 of 0x14e is set, fire its slot 0x24.
//  - state 4: when bit 1 of 0x14e is set, fire slot 0x24, go to state 0, unlink
//    and clear byte 0x216.
void func_0202118c(ds_ptr self, s32 arg) {
    UnkVal radius;
    ds_ptr owner;
    u32 i;

    radius.v = PROXIMITY_RADIUS;
    if (self->b1bc != 0) {
        if (link_owner(self) != 0 && (link_owner(self)->flags & STATUS_MASK)) {
            link_set(&self->link, 0);
        }
    }

    switch (self->b1bc) {
        case 0: {
            for (i = 0; i < DS_GLOBAL(Game, data_021027f8).count; i++) {
                ds_ptr player = DS_GLOBAL(PlayerTable, data_0210930c).players[i];
                if (player != 0) {
                    Vec3 v;
                    v.x = player->pos.x;
                    v.y = player->pos.y;
                    v.z = player->pos.z;
                    if (func_0201eec4(&self->pos, &v, radius)) {
                        if (self->marker != 0) {
                            self->marker->b39c = 1;
                        }
                    } else {
                        if (self->marker != 0) {
                            self->marker->b39c = 0;
                        }
                    }
                }
            }
            break;
        }
        case 1:
            self->marker->b39c = 0;
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x56, 0, 1, 0);
            if (link_owner(self) != 0) {
                link_owner(self)->action(0x53, 0, 1, 0);
            }
            self->b1bc = 2;
            self->b216 = 1;
            break;
        case 2:
            if (flag_bit1(self) == 1) {
                if (link_owner(self) != 0) {
                    if (func_0200c8c4(link_owner(self), 2) != 0x1b8) {
                        s32 anim = 0xe1;
                        if (DS_FIELD_R(u16, link_owner(self), 0x6e8) == 0x17) {
                            anim = 0xe2;
                        }
                        func_020063d4(link_owner(self), anim, 0);
                    } else {
                        u8 anim2 = DS_ADDR(data_020eebbb)[DS_FIELD_R(u8, link_owner(self), 0x6bb) * 5];
                        if (anim2 != 0xfa) {
                            func_020063d4(link_owner(self), anim2, 0);
                        } else {
                            func_02006a50(link_owner(self), 3);
                        }
                    }
                }
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x56, 0, 0, 1);
                self->b1bc = 4;
            }
            if (link_owner(self) != 0 && flag_bit1(link_owner(self)) == 1) {
                link_owner(self)->action(0, 1, 1, 0);
            }
            break;
        case 4:
            if (flag_bit1(self) == 1) {
                DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
                self->b1bc = 0;
                link_set(&self->link, 0);
                self->b216 = 0;
            }
            break;
    }
    func_02010384(self, arg);
}
}
