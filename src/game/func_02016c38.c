/* Converted from lsw2-cpp (func_02016c38) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

struct Owner;

typedef struct Link {
    ds_ptr owner;
    ds_ptr next;
} Link;

typedef struct Owner {
    ds_ptr head;
} Owner;

typedef struct Rot {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Rot;

typedef struct Global {
    u8 pad[0xa6];
    u16 v[6];
} Global;

/* Actor layout mirrored from the frozen ARM byte offsets. */
typedef struct Actor {
    u8 pad0[8];
    u32 flags;           /* 0x008 */
    u8 pad0C[8];
    u32 f14;             /* 0x014 */
    u8 pad18[0x6c];
    u32 f84;             /* 0x084 */
    u8 pad88[0x28];
    Vec3 pos;            /* 0x0b0 */
    u8 padBC[0xe];
    u16 rotY;            /* 0x0ca */
    u8 padCC[5];
    u8 fd1;              /* 0x0d1 */
    u8 padD2[2];
    u8 anim[0x7a];       /* 0x0d4 */
    u16 f14e;            /* 0x14e */
    u8 pad150[0x44];
    u32 f194;            /* 0x194 */
    u8 pad198[0x14];
    u8 f1ac;             /* 0x1ac */
    u8 f1ad;             /* 0x1ad */
    u8 pad1AE[0x1a];
    Link link;           /* 0x1c8 */
    u8 pad1D0[0x40];
    u16 f210;            /* 0x210 */
    u16 type;            /* 0x212 */
    u8 state;            /* 0x214 */
} Actor;

/* slot 0x24 action(self, arg0, arg1, arg2, arg3); slot 0x40 reset(self) */
typedef void (*ActorActionFn)(ds_ptr self, s32 a0, s32 a1, s32 a2, s32 a3);
typedef void (*ActorResetFn)(ds_ptr self);

enum {
    SCALE_ONE = 0x1000 /* 1.0 in 20.12 fixed point */
};

/* Word compare of the three Vec3 components. */
static s32 vec_ne(ds_ptr a, ds_ptr b) {
    if (DS_FIELD_R(s32, a, 0) != DS_FIELD_R(s32, b, 0) ||
        DS_FIELD_R(s32, a, 4) != DS_FIELD_R(s32, b, 4) ||
        DS_FIELD_R(s32, a, 8) != DS_FIELD_R(s32, b, 8)) {
        return 1;
    }
    return 0;
}

static void vec_set(ds_ptr d, ds_ptr s) {
    if (d != s) {
        DS_FIELD_W(s32, d, 0, DS_FIELD_R(s32, s, 0));
        DS_FIELD_W(s32, d, 4, DS_FIELD_R(s32, s, 4));
        DS_FIELD_W(s32, d, 8, DS_FIELD_R(s32, s, 8));
    }
}

/* Unlink l from its current owner's singly linked list, then push on owner's head. */
static void link_set(ds_ptr l, ds_ptr owner) {
    ds_ptr cur;
    ds_ptr *p;
    ds_ptr l_owner = DS_FIELD_R(ds_ptr, l, 0);

    if (l_owner != 0) {
        p = DS_FIELD_PTR(ds_ptr, l_owner, 0);
        cur = *p;
        if (cur != l) {
            do {
                p = DS_FIELD_PTR(ds_ptr, cur, 4);
                cur = *p;
            } while (cur != l);
        }
        *p = DS_FIELD_R(ds_ptr, l, 4);
    }
    if (owner != 0) {
        DS_FIELD_W(ds_ptr, l, 0, owner);
        DS_FIELD_W(ds_ptr, l, 4, DS_FIELD_R(ds_ptr, owner, 0));
        DS_FIELD_W(ds_ptr, owner, 0, l);
    } else {
        DS_FIELD_W(ds_ptr, l, 0, 0);
        DS_FIELD_W(ds_ptr, l, 4, 0);
    }
}

void func_02016c38(ds_ptr self_va, s32 state) {
    u16 type;
    s32 visible;
    ds_ptr obj;
    ds_ptr mark;
    ds_ptr mtx;
    ds_ptr rot;
    ds_ptr scale;

    switch (state) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        case 8:
            if ((u16) (DS_FIELD_R(u16, self_va, 0x212) + 0xff8c) > 1) {
                return;
            }
            DS_FIELD_W(u32, self_va, 0x084, 4);
            DS_FIELD_W(u32, self_va, 0x014, 0);
            DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x35, 0, 1, 0);
            func_0209f9d8(self_va + 0xd4);
            DS_FIELD_W(u16, self_va, 0x14e,
                       (u16) (DS_FIELD_R(u16, self_va, 0x14e) & ~1u));
            DS_FIELD_W(u8, self_va, 0x214, 8);
            DS_FIELD_W(u32, self_va, 0x194, 0x600);
            break;
        case 16:
            if ((u16) (DS_FIELD_R(u16, self_va, 0x212) + 0xff20) <= 1) {
                DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x35, 0, 1, 0);
            } else {
                DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0, 1, 1, 0);
            }
            DS_FIELD_W(u8, self_va, 0x214, 0x10);
            DS_FIELD_W(u32, self_va, 0x194, 0x800);
            break;
        case 7:
            DS_FIELD_W(u8, self_va, 0x214, (u8) state);
            DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x45, 1, 1, 0);
            DS_FIELD_W(u32, self_va, 0x194, 0);
            func_02016664(self_va);
            break;
        case 15:
            DS_FIELD_W(u8, self_va, 0x214, (u8) state);
            DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x58, 0, 1, 0);
            func_0209f9d8(self_va + 0xd4);
            if (DS_FIELD_R(u16, self_va, 0x212) == 0xa8) {
                DS_FIELD_W(u32, self_va, 0x008,
                           DS_FIELD_R(u32, self_va, 0x008) & ~0x20u);
            }
            break;
        case 20:
            DS_FIELD_W(u8, self_va, 0x214, (u8) state);
            type = DS_FIELD_R(u16, self_va, 0x212);
            if (type == 0x5c || type == 0x67 || type == 0xd5) {
                DS_FIELD_W(u32, self_va, 0x194, 0);
                DS_FIELD_W(u32, self_va, 0x008,
                           DS_FIELD_R(u32, self_va, 0x008) & ~1u);
                mark  = ds_stack_mark();
                rot   = ds_stack_alloc((u32) sizeof(Rot));
                scale = ds_stack_alloc((u32) sizeof(Vec3));
                mtx   = ds_stack_alloc(0x48u);
                DS_FIELD_W(u32, scale, 0, (u32) SCALE_ONE);
                DS_FIELD_W(u32, scale, 4, (u32) SCALE_ONE);
                DS_FIELD_W(u32, scale, 8, (u32) SCALE_ONE);
                DS_FIELD_W(s16, rot, 0, 0);
                DS_FIELD_W(s16, rot, 2, (s16) DS_FIELD_R(u16, self_va, 0x0ca));
                DS_FIELD_W(s16, rot, 4, 0);
                func_020accac(mtx, self_va + 0xb0, rot, scale);
                obj = func_02015138((u32) ((u16) (type + 1)), 0, mtx);
                ds_stack_restore(mark);
                if (vec_ne(obj + 0xb0u, self_va + 0xb0u)) {
                    vec_set(obj + 0xb0u, self_va + 0xb0u);
                    DS_FIELD_W(u8, obj, 0xd1, 1);
                }
                link_set(obj + 0x1c8u, (self_va != 0u) ? (self_va + 4u) : 0u);
                return;
            } else if (type == 0x181) {
                DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa6, 0x24);
                DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xa8, 0x5e);
                DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xaa, 0xa3);
                DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xac, 0xb1);
                DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xae, 0xd4);
                DS_FIELD_W(u16, DS_ADDR(data_02107890), 0xb0, 0x28);
                obj = func_0205e80c(0x6f8u, 0u, 4);
                if (obj != 0) {
                    mark  = ds_stack_mark();
                    rot   = ds_stack_alloc((u32) sizeof(Rot));
                    scale = ds_stack_alloc((u32) sizeof(Vec3));
                    mtx   = ds_stack_alloc(0x48u);
                    DS_FIELD_W(s16, rot, 0, 0);
                    DS_FIELD_W(s16, rot, 2, (s16) DS_FIELD_R(u16, self_va, 0x0ca));
                    DS_FIELD_W(s16, rot, 4, 0);
                    DS_FIELD_W(u32, scale, 0, (u32) SCALE_ONE);
                    DS_FIELD_W(u32, scale, 4, (u32) SCALE_ONE);
                    DS_FIELD_W(u32, scale, 8, (u32) SCALE_ONE);
                    func_020accac(mtx, self_va + 0xb0, rot, scale);
                    visible = 1;
                    if (DS_FIELD_R(u32, self_va, 0x008) & 0x80000000u) {
                        visible = 0;
                    }
                    obj = func_020029c4(obj, 2, 0x48u, visible, mtx);
                    ds_stack_restore(mark);
                }
                func_0202c498(obj + 0x5e0, 0xb);
                DS_VCALL(obj, 0x24, ActorActionFn, obj, 0x70, 1, 1, 0);
                func_02003998(obj, 10);
                DS_FIELD_W(u32, self_va, 0x008,
                           DS_FIELD_R(u32, self_va, 0x008) & ~1u);
                return;
            } else {
                DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x51, 0, 1, 0);
                DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x52, 0, 1, 0);
                func_0209f9d8(self_va + 0xd4);
                DS_FIELD_W(u32, self_va, 0x194, 0);
                func_02016664(self_va);
                type = DS_FIELD_R(u16, self_va, 0x212);
                if (type == 0x4b) {
                    DS_FIELD_W(u32, self_va, 0x194, 0x20);
                    DS_FIELD_W(u8, self_va, 0x1ad, 0);
                    DS_FIELD_W(u8, self_va, 0x1ac, 7);
                    DS_FIELD_W(u8, self_va, 0x214, 0);
                } else if (type == 0x54 || type == 0x110 || type == 0x12a) {
                    DS_FIELD_W(u32, self_va, 0x194, 0x100000);
                    DS_FIELD_W(u8, self_va, 0x1ad, 0);
                    DS_FIELD_W(u16, self_va, 0x210,
                               (u16) (DS_FIELD_R(u16, self_va, 0x210) & ~1u));
                    DS_VCALL(self_va, 0x40, ActorResetFn, self_va);
                } else if (type == 0x5e) {
                    DS_VCALL(self_va, 0x40, ActorResetFn, self_va);
                    DS_FIELD_W(u32, self_va, 0x194, 0);
                    DS_FIELD_W(u8, self_va, 0x1ad, 0);
                    DS_FIELD_W(u16, self_va, 0x210,
                               (u16) (DS_FIELD_R(u16, self_va, 0x210) & ~1u));
                }
            }
            break;
        case 26:
        case 27:
            DS_FIELD_W(u8, self_va, 0x214, (u8) state);
            type = DS_FIELD_R(u16, self_va, 0x212);
            if (type == 0x17 || type == 0x108 || type == 0x138) {
                func_02001990(self_va, 0);
                DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x35, 0, 1, 0);
                DS_FIELD_W(u16, self_va, 0x14e,
                           (u16) (DS_FIELD_R(u16, self_va, 0x14e) & ~1u));
                func_0209f9d8(self_va + 0xd4);
                DS_FIELD_W(u8, self_va, 0x214, 0x1b);
            } else if (type == 0xa4 || type == 0x96) {
                DS_FIELD_W(u32, self_va, 0x084, 4);
                func_02001990(self_va, 1);
                DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x35, 0, 1, 0);
                DS_FIELD_W(u16, self_va, 0x14e,
                           (u16) (DS_FIELD_R(u16, self_va, 0x14e) & ~1u));
                func_0209f9d8(self_va + 0xd4);
                DS_FIELD_W(u8, self_va, 0x214, 0x1b);
            } else if ((u16) (type + 0xff8c) <= 1) {
                DS_FIELD_W(u32, self_va, 0x084, 4);
                DS_FIELD_W(u32, self_va, 0x014, 0);
                DS_VCALL(self_va, 0x24, ActorActionFn, self_va, 0x35, 0, 1, 0);
                func_0209f9d8(self_va + 0xd4);
                DS_FIELD_W(u16, self_va, 0x14e,
                           (u16) (DS_FIELD_R(u16, self_va, 0x14e) & ~1u));
                DS_FIELD_W(u8, self_va, 0x214, 8);
                DS_FIELD_W(u32, self_va, 0x194, 0x600);
            } else {
                DS_FIELD_W(u32, self_va, 0x008,
                           DS_FIELD_R(u32, self_va, 0x008) | 2u);
            }
            break;
        default:
            break;
    }
}
