/* Converted from lsw2-cpp (func_02011974) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Base constructor of the entity class whose vtable is DS_GLOBAL(s32, data_020fcfb8).
 * `type` indexes the 16-byte per-type tables at 0x020f03ac..0x020f03b4. */

typedef struct {
    ds_ptr head;
    ds_ptr next;
} Link;

typedef struct {
    u32 f0;
    ds_ptr head;
} Owner;

typedef struct {
    u8 pad[4];
    u16 frames;
} AnimDef;

typedef struct {
    u8 pad[8];
    ds_ptr def;
} Anim;

typedef struct {
    u8 a;
    u8 b;
} Pair;

typedef struct {
    s32 v;
} UnkVal;

typedef struct {
    ds_ptr vtable;
    u8 pad04[4];
    u32 flags;
    u8 pad0c[4];
    ds_ptr cb10;
    ds_ptr cb14;
    ds_ptr cb18;
    u8 pad1c[0x68];
    u32 state;
    u8 pad88[0x4c];
    u8 animctl[0x74];
    ds_ptr anim;
    u8 pad14c[2];
    u16 h14e;
    u8 pad150[0x36];
    u16 h186;
    u8 pad188[0xc];
    u32 f194;
    u8 pad198[0x12];
    u16 h1aa;
    u8 b1ac;
    u8 pad1ad[0xf];
    u8 b1bc;
    u8 pad1bd;
    u16 h1be;
    u8 b1c0;
    u8 b1c1;
    u8 pad1c2[2];
    u32 f1c4;
    u32 f1c8;
    u32 f1cc;
    Link link;
    u8 b1d8;
    u8 b1d9;
    u8 b1da;
    u8 b1db;
    u8 b1dc;
    u8 pad1dd;
    Pair slots[25];
    u16 h210;
    u16 type_id;
    u8 b214;
    u8 b215;
} Entity;

typedef struct {
    u16 v;
    u8 pad[14];
} ColU16;

typedef struct {
    u8 v;
    u8 pad[15];
} ColU8;

typedef struct {
    u32 v;
    u8 pad[12];
} ColU32;

static inline void link_set(ds_ptr l, ds_ptr owner) {
    ds_ptr head = DS_FIELD_R(ds_ptr, l, 0x0u);
    ds_ptr new_head = (owner != 0u) ? owner + (u32)0x4u : 0u;
    if (head != 0u) {
        ds_ptr cur = *DS_PTR(ds_ptr, head);
        ds_ptr *p = DS_PTR(ds_ptr, head);
        if (cur != l) {
            do {
                p = DS_FIELD_PTR(ds_ptr, cur, 0x4u);
                cur = *p;
            } while (cur != l);
        }
        *p = DS_FIELD_R(ds_ptr, l, 0x4u);
    }
    if (new_head != 0u) {
        DS_FIELD_W(ds_ptr, l, 0x0u, new_head);
        DS_FIELD_W(ds_ptr, l, 0x4u, *DS_PTR(ds_ptr, new_head));
        *DS_PTR(ds_ptr, new_head) = l;
    } else {
        DS_FIELD_W(ds_ptr, l, 0x0u, 0u);
        DS_FIELD_W(ds_ptr, l, 0x4u, 0u);
    }
}

static inline ds_ptr entity_anim(ds_ptr self) {
    ds_ptr anim = DS_FIELD_R(ds_ptr, self, 0x148u);
    return anim != 0u ? anim : 0u;
}

static inline s32 anim_frame_count(ds_ptr self) {
    ds_ptr anim = DS_FIELD_R(ds_ptr, self, 0x148u);
    if (anim != 0u) {
        ds_ptr def = DS_FIELD_R(ds_ptr, anim, 0x8u);
        return (s32) ((s32) DS_FIELD_R(u16, def, 0x4u) << 12) >> 12;
    }
    return 0;
}

ds_ptr func_02011974(ds_ptr self, u32 type, u32 attr, s32 arg3) {
    Pair *p;
    s32 last;
    UnkVal u;
    u8 b;
    u16 h;
    u32 info;
    ds_ptr animctl = self + (u32)0xd4u;
    ds_ptr typed = (u32)type << 4;

    func_0200fe94(self, 4, 0x276, (s32) attr, arg3);
    DS_FIELD_W(ds_ptr, self, 0x0u, DS_ADDR(data_020fcfb8));
    DS_FIELD_W(u32, self, 0x1c8u, 0u);
    DS_FIELD_W(u32, self, 0x1ccu, 0u);
    DS_FIELD_W(ds_ptr, self, 0x1d0u, 0u);
    DS_FIELD_W(ds_ptr, self, 0x1d4u, 0u);
    p = DS_FIELD_PTR(Pair, self, 0x1deu);
    do {
        p->a = 0xff;
        p->b = 0;
        p++;
    } while (p < DS_PTR(Pair, self + (u32)0x210u));
    func_020101cc((s32) self, (s32) DS_FIELD_R(u16, DS_ADDR(data_020f03ac), typed));
    link_set(self + (u32)0x1d0u, 0u);
    DS_FIELD_W(u32, self, 0x1c4u, 0u);
    DS_FIELD_W(u16, self, 0x1beu, 0u);
    DS_FIELD_W(u8, self, 0x1bcu, 0u);
    DS_FIELD_W(u8, self, 0x1d9u, 0u);
    DS_FIELD_W(u8, self, 0x1c1u, 0u);
    DS_FIELD_W(u8, self, 0x1c0u, 0u);
    DS_FIELD_W(u8, self, 0x1dcu, 0u);
    DS_FIELD_W(u8, self, 0x1d8u, 0u);
    DS_FIELD_W(u8, self, 0x1dau, 0u);
    DS_FIELD_W(u8, self, 0x1dbu, 0u);
    info = DS_FIELD_R(u32, DS_ADDR(data_020f03b4), typed);
    DS_FIELD_W(u32, self, 0x194u, info);
    DS_FIELD_W(u16, self, 0x212u, (u16) type);
    DS_FIELD_W(u8, self, 0x215u, 0x56u);
    DS_FIELD_W(u8, self, 0x214u, 0u);
    DS_FIELD_W(u16, self, 0x210u, 0u);
    DS_FIELD_W(u32, self, 0x84u, 4u);
    DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) | 0x1000000u);
    func_02001990(self, 1);
    DS_FIELD_W(u16, self, 0x186u, (u16) (DS_FIELD_R(u16, self, 0x186u) & ~(u16) 2u));
    DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 1, 1, 0);
    {
        u16 tid = DS_FIELD_R(u16, self, 0x212u);
        if (tid == 0xadu || tid == 0xb9u || tid == 0x142u || tid == 0x133u ||
            tid == 0x134u || tid == 0x165u || tid == 0xfcu || tid == 0x41u ||
            tid == 0x178u || tid == 0xe9u || tid == 0x172u || tid == 0xeeu ||
            tid == 0xf7u) {
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0x8a, 1, 1, 0);
        }
        if (tid == 0x45u || tid == 0x165u) {
            DS_FIELD_W(u16, self, 0x14eu, (u16) (DS_FIELD_R(u16, self, 0x14eu) & ~(u16) 4u));
        }
    }
    if (entity_anim(self) != 0u) {
        last = anim_frame_count(self) - 1;
        if (last > 2) {
            u.v = (s32) ((u32) func_02062a7c(0, last) << 12);
            func_0209f948(animctl, u.v);
        }
    }
    {
        u16 tid = DS_FIELD_R(u16, self, 0x212u);
        if (tid == 0x5du || tid == 0x68u || tid == 0xd6u) {
            DS_VCALL(self, 0x24u, void (*)(ds_ptr, s32, s32, s32, s32), self, 0, 0, 1, 0);
            func_0209f9d8(animctl);
        }
    }
    b = DS_FIELD_R(u8, DS_ADDR(data_020f03ae), typed);
    if (b != 0) {
        DS_FIELD_W(u8, self, 0x1c1u, b);
        if (type != 1u) {
            DS_FIELD_W(u16, self, 0x210u, (u16) (DS_FIELD_R(u16, self, 0x210u) | 1u));
        }
        DS_FIELD_W(ds_ptr, self, 0x14u, DS_ADDR(func_020160f4));
        DS_FIELD_W(u32, self, 0x84u, 0x10u);
        {
            u16 tid = DS_FIELD_R(u16, self, 0x212u);
            if (tid == 0xd6u) {
                DS_FIELD_W(u32, self, 0x84u, 0xau);
            }
            if (tid == 0x96u) {
                DS_FIELD_W(u32, self, 0x84u, 3u);
            }
        }
    } else if ((info & 0x20000u) != 0u) {
        DS_FIELD_W(u32, self, 0x84u, 8u);
        DS_FIELD_W(ds_ptr, self, 0x18u, DS_ADDR(func_02016090));
    }
    if (type - 0x13cu <= 1u) {
        DS_FIELD_W(u16, self, 0x210u, (u16) (DS_FIELD_R(u16, self, 0x210u) | 1u));
    }
    b = DS_FIELD_R(u8, DS_ADDR(data_020f03af), typed);
    if (b != 0) {
        DS_FIELD_W(u8, self, 0x1acu, b);
    }
    h = DS_FIELD_R(u16, DS_ADDR(data_020f03b0), typed);
    if (h != 0) {
        DS_FIELD_W(u16, self, 0x1aau, h);
    }
    if (type == 0x56u || type == 0x7du || type == 0x12fu) {
        DS_FIELD_W(u32, self, 0x84u, 0x14u);
    }
    if (type == 0xa9u || type == 0x8du) {
        DS_FIELD_W(u32, self, 0x84u, 0x15u);
    }
    if (type == 0x7du || type == 0x12fu) {
        DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) & ~(u32) 1u);
    }
    if (type == 0x7bu) {
        DS_FIELD_W(u16, self, 0x210u, (u16) (DS_FIELD_R(u16, self, 0x210u) | 1u));
        DS_FIELD_W(ds_ptr, self, 0x10u, DS_ADDR(func_02016154));
        DS_FIELD_W(u32, self, 0x84u, 0x17u);
    }
    if (type == 0x173u || type == 0xf1u || DS_FIELD_R(u16, self, 0x212u) == 0x112u) {
        DS_FIELD_W(u16, self, 0x210u, (u16) (DS_FIELD_R(u16, self, 0x210u) | 1u));
        DS_FIELD_W(ds_ptr, self, 0x18u, DS_ADDR(func_020161a8));
        DS_FIELD_W(u32, self, 0x84u, 0x1au);
    }
    if (type == 0x9bu) {
        DS_FIELD_W(u16, self, 0x210u, (u16) (DS_FIELD_R(u16, self, 0x210u) | 1u));
    }
    if (type == 0xeu) {
        DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) | 0x20u);
    }
    if (type == 0x197u || type == 0x198u || type == 0x19du) {
        DS_FIELD_W(u32, self, 0x84u, 0xdu);
        DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) & ~(u32) 0x221u);
        DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) | 0x1000000u);
        func_02001990(self, 1);
        DS_FIELD_W(ds_ptr, self, 0x10u, DS_ADDR(func_0201621c));
    }
    if (type == 0x175u || (type >= 0x18cu && type <= 0x196u)) {
        DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) & ~(u32) 1u);
        func_020140f8(self);
    }
    if (type == 0x1b3u) {
        func_020140f8(self);
        DS_FIELD_W(u16, self, 0x210u, (u16) (DS_FIELD_R(u16, self, 0x210u) | 1u));
    }
    if (DS_FIELD_R(u16, self, 0x212u) == 0x133u) {
        DS_FIELD_W(u16, self, 0x1beu, 5u);
    }
    if (DS_FIELD_R(u16, self, 0x212u) == 0xf3u) {
        DS_FIELD_W(u16, self, 0x1beu, 0x258u);
    }
    if (type == 0xd9u || type == 0xaau || type == 0x9cu || type == 0x9bu || type == 0x1au || type == 0x1cu || type == 0x61u ||
        type == 0x6fu || type == 0x8cu || type == 0x1du || type == 0x8fu || type == 0x11du) {
        DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) | 0x4000000u);
    }
    if (DS_FIELD_R(u16, self, 0x212u) == 0x6fu) {
        DS_FIELD_W(u32, self, 0x8u, DS_FIELD_R(u32, self, 0x8u) & ~(u32) 0x1000000u);
    }
    if (DS_FIELD_R(u16, self, 0x212u) == 0xa6u) {
        DS_FIELD_W(u32, self, 0x84u, 0x1cu);
    }
    return self;
}
