/* Converted from lsw2-cpp (func_02091688) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* DS memory layouts (byte offsets) recovered from the frozen ARM. */
typedef struct Entity91688 {
    ds_ptr vtable;              /* 0x00 */
    u8 pad04[0x1C - 0x4];
    u8 type;                    /* 0x1C (ldrb) */
    u8 pad1D[0x24 - 0x1D];
    s32 id;                     /* 0x24 */
    u8 pad28[0x38 - 0x28];
    u8 state;                   /* 0x38 (strb) */
} Entity91688;

typedef struct Slot91688 {
    u8 pad00[0x8];
    u32 flags;                  /* 0x08 */
} Slot91688;

typedef struct Node91688 {
    ds_ptr ent;                 /* 0x00 */
    ds_ptr next;                /* 0x04 */
} Node91688;

typedef struct Owner91688 {
    u8 pad00[0x4];
    ds_ptr list;                /* 0x04 */
    u8 pad08[0x4C - 0x8];
    ds_ptr slots[4];            /* 0x4C */
} Owner91688;

void game_party_poll_triggers(ds_ptr arg0) {
    ds_ptr mark;
    ds_ptr msg_va;
    ds_ptr node;
    ds_ptr next;
    ds_ptr ent;
    ds_ptr queue;
    ds_ptr slot;
    s32 hit;
    u8 i;

    /* ARM: sub sp, sp, #0x1c reserves a 7-word message buffer at sp+0. */
    mark = ds_stack_mark();
    msg_va = ds_stack_alloc(0x1Cu);

    /* ldr r7, [r10, #0x4] */
    node = DS_FIELD_R(ds_ptr, arg0, 0x4u);
    if (node == 0) {
        ds_stack_restore(mark);
        return;
    }
    /* ldr r9, .L_020917a8 -> data_0210794c */
    queue = DS_ADDR(data_0210794c);
    do {
        /* ldr r8, [r7, #0x0] / ldr r7, [r7, #0x4] */
        next = DS_FIELD_R(ds_ptr, node, 0x4u);
        ent  = DS_FIELD_R(ds_ptr, node, 0x0u);
        /* ldrb r0, [r8, #0x1c]; add 0xfb; and 0xff; cmp 5; bhi */
        if ((u8)(DS_FIELD_R(u8, ent, 0x1Cu) + 0xFBu) <= 5u) {
            hit = 0;
            for (i = 0; i < 4; i++) {
                /* add r0, r10, r6, lsl #2; ldr r1, [r0, #0x4c] */
                slot = DS_FIELD_R(ds_ptr, arg0 + (u32)i * 4u, 0x4Cu);
                if (slot != 0 &&
                    /* ldr r0, [r1, #0x8]; tst r0, #0x802 */
                    (DS_FIELD_R(u32, slot, 0x8u) & 0x802u) == 0 &&
                    /* add r0, r1, #0xce; add 0x500; bl func_0204a880 */
                    func_0204a880(slot + 0x5CEu) != 0 &&
                    /* ldr r2, [r0,#0]; ldr r2, [r2,#0xc]; blx r2 (vtable slot 0x0c) */
                    DS_VCALL(ent, 0x0Cu, s32 (*)(ds_ptr, ds_ptr), ent, slot + 0xB0u) != 0) {
                    hit = 1;
                    /* bl func_020976e0(ent, slot) */
                    if (func_020976e0(ent, slot) != 0) {
                        /* ldr r0, [r4,#0] / tst r0, #0x40 */
                        if ((DS_GLOBAL(u32, data_027e02a8) & 0x40u) == 0) {
                            /* mov r0, r10; mov r1, r8; bl func_0209678c */
                            func_0209678c((s32)arg0, ent);
                        } else {
                            /* ldr r1, [r8,#0x24]; str r1, [sp,#0] */
                            DS_FIELD_W(s32, msg_va, 0x0u, DS_FIELD_R(s32, ent, 0x24u));
                            /* mov r0, r9; mov r1,#0x1b; add r2,sp,#0; mov r3,#0xff */
                            func_020b04f0(queue, 0x1Bu, msg_va, 0xFFu);
                        }
                    }
                }
            }
            if (hit == 0) {
                /* strb r0, [r8, #0x38] */
                DS_FIELD_W(u8, ent, 0x38u, 0u);
            }
        }
        node = next;
    } while (node != 0);
    ds_stack_restore(mark);
}
