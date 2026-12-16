/* Converted from lsw2-cpp (func_0200f744) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "ds_debug.h"
#include "game_protos.h"

/* ds_vec3 from ds_types.h is the exact 12-byte ARM9 Vec3 layout. */
typedef ds_vec3 Vec3;

typedef struct Obj {
    ds_ptr vtable;   /* +0x00 */
    u8 pad4[0x4];    /* +0x04 */
    u32 flags;       /* +0x08 */
    u8 padC[0x3];    /* +0x0C */
    u8 fF;           /* +0x0F */
    u8 pad10[0x50];  /* +0x10 */
    Vec3 f60;        /* +0x60 */
    u8 pad6C[0xC];   /* +0x6C */
    Vec3 f78;        /* +0x78 */
    u8 pad84[0x2C];  /* +0x84 */
    Vec3 fB0;        /* +0xB0 */
    u8 padBC[0x15];  /* +0xBC */
    u8 fD1;          /* +0xD1 */
} Obj;

typedef struct Node {
    ds_ptr obj;   /* +0x00 */
    ds_ptr next;  /* +0x04 */
} Node;

typedef struct List {
    ds_ptr head;   /* +0x00 */
    ds_ptr first;  /* +0x04 */
    u8 pad8[0x30]; /* +0x08 */
} List;

typedef struct Game {
    u8 pad0[0x68];
    ds_ptr f68;             /* +0x68 */
    u8 pad6C[0x924 - 0x6C];
    u8 f924;                /* +0x924 */
} Game;

typedef struct Glb {
    u8 pad[0xFC];
    s32 fc; /* +0xFC */
} Glb;

enum {
    FX32_ONE = 0x1000 /* 1.0 in 20.12 fixed point */
};

/* Pass 1 (list from r0): objects with flag 0x2 call vtable slot 0x14 then slot
 * 0x04 when fF is 1, else set fF to 1; other objects call slot 0x0c unless a
 * 0x240002 flag is set. Pass 2 (cur_list): flag 0x100000 set, no 0x240002 flag:
 * flag 0x4 goes to func_02092b74, otherwise f60 is copied to f78, f78 is added
 * to fB0 and fD1 is set when fB0 changes. Pass 3 (list): slot 0x10 when a
 * 0x101000 flag is set and (flags & 3) == 1. The tail runs only when
 * DS_GLOBAL(s32, data_027e02a4) is 0. */
void game_world_step_object_list(ds_ptr list_va) {
    ds_ptr node;
    ds_ptr obj;
    ds_ptr p;
    s32 idx;
    bool frozen = (DS_GLOBAL(s32, data_027e02a4) == 0 &&
                   list_va == DS_ADDR(data_021019f4) &&
                   ds_debug_is_world_frozen());

    /* Pass 1: ldr r4,[fp,#4] -> list->first at +0x04. */
    if (!frozen) {
    node = DS_FIELD_R(ds_ptr, list_va, 4u);
    while (node != 0u) {
        obj = DS_FIELD_R(ds_ptr, node, 0u); /* ldr r5,[r4] */
        if ((DS_FIELD_R(u32, obj, 8u) & 2u) == 2u) {
            ds_ptr next = DS_FIELD_R(ds_ptr, node, 4u); /* ldr r4,[r4,#4] */
            if (DS_FIELD_R(u8, obj, 0xFu) == 1u) {      /* ldrb r0,[r5,#15] */
                DS_VCALL(obj, 0x14u, void (*)(ds_ptr), obj); /* ldr r1,[r1,#20] */
                if (obj != 0u) {                             /* cmp r5,#0 */
                    DS_VCALL(obj, 0x04u, void (*)(ds_ptr), obj); /* ldr r1,[r1,#4] */
                }
            } else {
                DS_FIELD_W(u8, obj, 0xFu, 1u); /* strb r8,[r5,#15] */
            }
            node = next;
        } else {
            if ((DS_FIELD_R(u32, obj, 8u) & 0x240002u) == 0u) { /* tst r1,r6 */
                /* ldr r7,[pc,#740] @304 = data_020ff9a0; ldr r1,[r7]. */
                ds_ptr slot_arg = DS_FIELD_R(ds_ptr, DS_ADDR(data_020ff9a0), 0u);
                DS_VCALL(obj, 0x0Cu, void (*)(ds_ptr, s32), obj, (s32)slot_arg);
            }
            node = DS_FIELD_R(ds_ptr, node, 4u);
        }
    }

    idx = DS_GLOBAL(s32, data_027e02a4);
    if (idx == 0 && list_va == DS_ADDR(data_021019f4)) {
        if ((DS_GLOBAL(s32, data_027e02a8) & 3) == 0) {
            func_01ff8874();
        }
        if (DS_GLOBAL(Game, data_0210930c).f924 != 0u) { /* ldrb r1,[r0,#0x924] */
            func_0208fbd8(DS_GLOBAL(Game, data_0210930c).f68); /* ldr r0,[r0,#0x68] */
        }
    }

    /* Pass 2: recompute the current list (ldr r0/r1/r2 at 0xf4..0xfc). */
    idx = DS_GLOBAL(s32, data_027e02a4);
    node = DS_FIELD_R(ds_ptr, DS_ADDR(data_021019f4) + (u32)idx * 56u, 4u);
    while (node != 0u) {
        obj = DS_FIELD_R(ds_ptr, node, 0u); /* ldr r1,[sl] */
        if ((DS_FIELD_R(u32, obj, 8u) & 0x100000u) != 0u && /* tst r0,#0x100000 */
            (DS_FIELD_R(u32, obj, 8u) & 0x240002u) == 0u) { /* tst r0,r4 */
            if ((DS_FIELD_R(u32, obj, 8u) & 4u) == 4u) {     /* and r0,r0,#4 */
                game_physics_step_actor(DS_ADDR(data_0210930c), obj);
            } else {
                u32 px, py, pz;
                /* vec_set(&obj->f78, &obj->f60): three word ldr/str pairs. */
                DS_FIELD_W(u32, obj, 0x78u, DS_FIELD_R(u32, obj, 0x60u));
                DS_FIELD_W(u32, obj, 0x7Cu, DS_FIELD_R(u32, obj, 0x64u));
                DS_FIELD_W(u32, obj, 0x80u, DS_FIELD_R(u32, obj, 0x68u));
                /* pos = obj->fB0 + obj->f78 (add r3/ip/r2). */
                px = DS_FIELD_R(u32, obj, 0xB0u) + DS_FIELD_R(u32, obj, 0x78u);
                py = DS_FIELD_R(u32, obj, 0xB4u) + DS_FIELD_R(u32, obj, 0x7Cu);
                pz = DS_FIELD_R(u32, obj, 0xB8u) + DS_FIELD_R(u32, obj, 0x80u);
                /* vec_ne(&obj->fB0, &pos): cmp/cmpeq chain -> movne/moveq. */
                if (DS_FIELD_R(u32, obj, 0xB0u) != px ||
                    DS_FIELD_R(u32, obj, 0xB4u) != py ||
                    DS_FIELD_R(u32, obj, 0xB8u) != pz) {
                    DS_FIELD_W(u32, obj, 0xB0u, px);
                    DS_FIELD_W(u32, obj, 0xB4u, py);
                    DS_FIELD_W(u32, obj, 0xB8u, pz);
                    DS_FIELD_W(u8, obj, 0xD1u, 1u); /* strb r5,[r1,#209] */
                }
            }
        }
        node = DS_FIELD_R(ds_ptr, node, 4u); /* ldr sl,[sl,#4] */
    }
    }

    /* Pass 3: for (node = list->first; node; node = node->next). */
    node = DS_FIELD_R(ds_ptr, list_va, 4u); /* ldr r5,[fp,#4] */
    while (node != 0u) {
        obj = DS_FIELD_R(ds_ptr, node, 0u); /* ldr r0,[r5] */
        if ((DS_FIELD_R(u32, obj, 8u) & 0x101000u) != 0u && /* tst r1,r4 (0x101000) */
            (DS_FIELD_R(u32, obj, 8u) & 3u) == 1u) {       /* and r1,r1,#3 */
            DS_VCALL(obj, 0x10u, void (*)(ds_ptr), obj);   /* ldr r1,[r1,#16] */
        }
        node = DS_FIELD_R(ds_ptr, node, 4u); /* ldr r5,[r5,#4] */
    }

    /* ARM @0x1f4: ldr r0,[pc,#180] @30c; ldr r0,[r0]; cmp r0,#0;
     * addne sp,sp,#28; popne {...pc} -> early return. */
    if (DS_GLOBAL(s32, data_027e02a4) != 0) {
        return;
    }
    func_02090d48((s32)DS_ADDR(data_0210930c));
    func_0200fb9c(list_va); /* mov r0,fp */

    if (!frozen && (DS_GLOBAL(s32, data_027e02a8) & 3) == 0) {
        func_020184dc(DS_ADDR(data_02101ae4));
        func_020bbaf8(0u, FX32_ONE); /* mov r0,#0; mov r1,#0x1000 */
        /* bl func_020aaea8; cmp r0,#0; addne r0,r0,#4; mov r1,#0. */
        p = func_020aaea8();
        if (p != 0u) {
            p += 4u;
        }
        func_020c0f98((s32) p, 0);
    }
    MTX_Identity33_(DS_ADDR(data_027e0cd0));
    /* ldr r2,[r1,#0xfc]; bic r2,r2,#0xa4; str r2,[r1,#0xfc]. */
    DS_GLOBAL(Glb, NNS_G3dGlb).fc &= ~(s32)0xA4;
    func_020c42dc(DS_ADDR(data_020ff9b4));

    /* add r0,sp,#4; str 0x1000 at sp+4/+8/+12; bl func_020c4304. */
    {
        ds_ptr mark = ds_stack_mark();
        ds_ptr scale_va = ds_stack_alloc(12u);
        DS_FIELD_W(u32, scale_va, 0u, (u32)FX32_ONE);
        DS_FIELD_W(u32, scale_va, 4u, (u32)FX32_ONE);
        DS_FIELD_W(u32, scale_va, 8u, (u32)FX32_ONE);
        func_020c4304(scale_va);
        ds_stack_restore(mark);
    }
    func_020c4234();
    /* bl func_020aaea8; cmp r0,#0; addne r0,r0,#4; bl func_020c0fb8. */
    p = func_020aaea8();
    if (p != 0u) {
        p += 4u;
    }
    func_020c0fb8((s32) p);
}
