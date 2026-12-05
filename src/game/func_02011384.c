/* Converted from lsw2-cpp (func_02011384) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Base constructor of the entity class whose vtable is DS_GLOBAL(s32, data_020fcfb8): the derived
 * constructor func_0201e754 (src/auto/func_0201e754.cpp) calls it first and then
 * installs its own vtable. `type` indexes the 16-byte per-type tables at
 * DS_ADDR(data_020f03ac)..DS_ADDR(data_020f03b4); most of the body applies per-type overrides of
 * the state, callbacks and flags set up by the common prologue.
 *
 * All fields reachable from this unit are 32-bit DS values: callback fields hold DS function
 * addresses (ds_ptr), never host function pointers, so the host struct keeps the ARM9 layout.
 * The vtable itself stays in the ROM data and is only replaced at offset 0.
 */

typedef struct Link {
    ds_ptr head;
    ds_ptr next;} Link;

typedef struct Owner {
    u32 f0;
    ds_ptr head;} Owner;

typedef struct {
    u8 pad[4];
    u16 frames;} AnimDef;

typedef struct {
    u8 pad[8];
    ds_ptr def;} Anim;

typedef struct {
    u8 a;
    u8 b;} Pair;

typedef struct {
    s32 v;} UnkVal;

typedef struct Entity {
    ds_ptr vtable;
    u8 pad04[4];
    u32 flags;
    u8 pad0c[4];
    ds_ptr cb10;                  /* 0x10: DS address of callback */
    ds_ptr cb14;                  /* 0x14 */
    ds_ptr cb18;                  /* 0x18 */
    u8 pad1c[0x68];
    u32 state;                    /* 0x84 */
    u8 pad88[0x4c];
    u8 animctl[0x74];             /* 0xd4 */
    ds_ptr anim;                  /* 0x148 */
    u8 pad14c[2];
    u16 h14e;                     /* 0x14e */
    u8 pad150[0x36];
    u16 h186;                     /* 0x186 */
    u8 pad188[0xc];
    u32 f194;                     /* 0x194 */
    u8 pad198[0x12];
    u16 h1aa;                     /* 0x1aa */
    u8 b1ac;                      /* 0x1ac */
    u8 pad1ad[0xf];
    u8 b1bc;                      /* 0x1bc */
    u8 pad1bd;
    u16 h1be;                     /* 0x1be */
    u8 b1c0;                      /* 0x1c0 */
    u8 b1c1;                      /* 0x1c1 */
    u8 pad1c2[2];
    u32 f1c4;                     /* 0x1c4 */
    u32 f1c8;                     /* 0x1c8 */
    u32 f1cc;                     /* 0x1cc */
    Link link;                    /* 0x1d0 head, 0x1d4 next */
    u8 b1d8;
    u8 b1d9;
    u8 b1da;
    u8 b1db;
    u8 b1dc;
    u8 pad1dd;
    Pair slots[25];               /* 0x1de .. 0x210 */
    u16 h210;                     /* 0x210 */
    u16 type_id;                  /* 0x212 */
    u8 b214;
    u8 b215;} Entity;

/* One column of the 16-byte per-type rows (the other columns are not read here). */
typedef struct {
    u16 v;
    u8 pad[14];} ColU16;

typedef struct {
    u8 v;
    u8 pad[15];} ColU8;

typedef struct {
    u32 v;
    u8 pad[12];} ColU32;

/* Detach l from its list and link it at the head owned by owner (or clear it
 * when owner is null). All link fields are 32-bit DS addresses: p/cur hold DS
 * addresses, and every read/write goes through DS_FIELD_* at the ARM offset. */
static inline void link_set(ds_ptr l, ds_ptr owner) {
    ds_ptr p;
    ds_ptr cur;
    ds_ptr new_head;

    p        = DS_FIELD_R(ds_ptr, l, 0); /* l->head */
    new_head = (owner != 0u) ? (ds_ptr)((u32)owner + 4u) : 0u; /* &owner->head */
    if (p != 0u) {
        cur = DS_FIELD_R(ds_ptr, p, 0); /* cur = *p */
        if (cur != l) {
            do {
                p   = (ds_ptr)((u32)cur + 4u);      /* &cur->next */
                cur = DS_FIELD_R(ds_ptr, cur, 4);   /* cur = cur->next */
            } while (cur != l);
        }
        DS_FIELD_W(ds_ptr, p, 0, DS_FIELD_R(ds_ptr, l, 4)); /* *p = l->next */
    }
    if (new_head != 0u) {
        DS_FIELD_W(ds_ptr, l, 0, new_head);
        DS_FIELD_W(ds_ptr, l, 4, DS_FIELD_R(ds_ptr, new_head, 0));
        DS_FIELD_W(ds_ptr, new_head, 0, l);
    } else {
        DS_FIELD_W(ds_ptr, l, 0, 0);
        DS_FIELD_W(ds_ptr, l, 4, 0);
    }
}

static inline ds_ptr entity_anim(ds_ptr self) {
    ds_ptr a = DS_FIELD_R(ds_ptr, self, 0x148u); /* self->anim */
    return a != 0u ? a : 0u;
}

static inline s32 anim_frame_count(ds_ptr self) {
    ds_ptr a = DS_FIELD_R(ds_ptr, self, 0x148u); /* self->anim */
    ds_ptr def;
    if (a == 0u) {
        return 0;
    }
    /* def is a DS address at Anim+8; frames is a u16 at AnimDef+4. */
    def = DS_FIELD_R(ds_ptr, a, 8);
    if (def == 0u) {
        return 0;
    }
    return ((s32)DS_FIELD_R(u16, def, 4) << 12) >> 12;
}

ds_ptr func_02011384(ds_ptr self, u32 type, u32 attr, s32 arg3) {
    Entity *e = DS_PTR(Entity, self);
    Pair *p;
    s32 last;
    UnkVal u;
    u8 b;
    u16 h;
    u32 info;

    func_0200fe94(self, 4, 0x276, (s32)attr, arg3);
    DS_FIELD_W(u32, self, 0x0, DS_ADDR(data_020fcfb8)); /* vtable */
    e->f1c8                  = 0;
    e->f1cc                  = 0;
    e->link.head             = 0;
    e->link.next             = 0;
    p                        = e->slots;
    do {
        p->a = 0xff;
        p->b = 0;
        p++;
    } while (p < e->slots + 25);
    func_020101cc((s32)self, DS_PTR(ColU16, DS_ADDR(data_020f03ac))[type].v);
    link_set((ds_ptr)((u32)self + 0x1d0u), 0); /* &self->link */
    e->f1c4    = 0;
    e->h1be    = 0;
    e->b1bc    = 0;
    e->b1d9    = 0;
    e->b1c1    = 0;
    e->b1c0    = 0;
    e->b1dc    = 0;
    e->b1d8    = 0;
    e->b1da    = 0;
    e->b1db    = 0;
    info       = DS_PTR(ColU32, DS_ADDR(data_020f03b4))[type].v;
    e->f194    = info;
    e->type_id = (u16)type;
    e->b215    = 0x56;
    e->b214    = 0;
    e->h210    = 0;
    e->state   = 4;
    e->flags  |= 0x1000000;
    func_02001990(self, 1);
    e->h186 &= ~2;
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
    if (e->type_id == 0xad || e->type_id == 0xb9 || e->type_id == 0x142 || e->type_id == 0x133 ||
        e->type_id == 0x134 || e->type_id == 0x165 || e->type_id == 0xfc || e->type_id == 0x41 ||
        e->type_id == 0x178 || e->type_id == 0xe9 || e->type_id == 0x172 || e->type_id == 0xee ||
        e->type_id == 0xf7) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
    }
    if (e->type_id == 0x45 || e->type_id == 0x165) {
        e->h14e &= ~4;
    }
    /* Entities with more than three animation frames start on a frame chosen
     * by func_02062a7c(0, last) (Q12 frame index into the animation control block). */
    if (entity_anim(self) != 0u) {
        last = anim_frame_count(self) - 1;
        if (last > 2) {
            u.v = (s32)((u32)func_02062a7c(0, last) << 12);
            func_0209f948((ds_ptr)((u32)self + 0xd4u), u.v);
        }
    }
    if (e->type_id == 0x5d || e->type_id == 0x68 || e->type_id == 0xd6) {
        DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
        func_0209f9d8((ds_ptr)((u32)self + 0xd4u));
    }
    b = DS_PTR(ColU8, DS_ADDR(data_020f03ae))[type].v;
    if (b != 0) {
        e->b1c1 = b;
        if (type != 1) {
            e->h210 |= 1;
        }
        e->cb14  = DS_ADDR(func_020160f4);
        e->state = 0x10;
        if (e->type_id == 0xd6) {
            e->state = 0xa;
        }
        if (e->type_id == 0x96) {
            e->state = 3;
        }
    } else if (info & 0x20000) {
        e->state = 8;
        e->cb18  = DS_ADDR(func_02016090);
    }
    if (type - 0x13c <= 1) {
        e->h210 |= 1;
    }
    b = DS_PTR(ColU8, DS_ADDR(data_020f03af))[type].v;
    if (b != 0) {
        e->b1ac = b;
    }
    h = DS_PTR(ColU16, DS_ADDR(data_020f03b0))[type].v;
    if (h != 0) {
        e->h1aa = h;
    }
    if (type == 0x56 || type == 0x7d || type == 0x12f) {
        e->state = 0x14;
    }
    if (type == 0xa9 || type == 0x8d) {
        e->state = 0x15;
    }
    if (type == 0x7d || type == 0x12f) {
        e->flags &= ~1u;
    }
    if (type == 0x7b) {
        e->h210 |= 1;
        e->cb10  = DS_ADDR(func_02016154);
        e->state = 0x17;
    }
    if (type == 0x173 || type == 0xf1 || e->type_id == 0x112) {
        e->h210 |= 1;
        e->cb18  = DS_ADDR(func_020161a8);
        e->state = 0x1a;
    }
    if (type == 0x9b) {
        e->h210 |= 1;
    }
    if (type == 0xe) {
        e->flags |= 0x20;
    }
    if (type == 0x197 || type == 0x198 || type == 0x19d) {
        e->state = 0xd;
        e->flags &= ~0x221u;
        e->flags |= 0x1000000;
        func_02001990(self, 1);
        e->cb10 = DS_ADDR(func_0201621c);
    }
    if (type == 0x175 || (type >= 0x18c && type <= 0x196)) {
        e->flags &= ~1u;
        func_020140f8(self);
    }
    if (type == 0x1b3) {
        func_020140f8(self);
        e->h210 |= 1;
    }
    if (e->type_id == 0x133) {
        e->h1be = 5;
    }
    if (e->type_id == 0xf3) {
        e->h1be = 0x258;
    }
    if (type == 0xd9 || type == 0xaa || type == 0x9c || type == 0x9b || type == 0x1a || type == 0x1c || type == 0x61 ||
        type == 0x6f || type == 0x8c || type == 0x1d || type == 0x8f || type == 0x11d) {
        e->flags |= 0x4000000;
    }
    if (e->type_id == 0x6f) {
        e->flags &= ~0x1000000u;
    }
    if (e->type_id == 0xa6) {
        e->state = 0x1c;
    }
    return self;
}
