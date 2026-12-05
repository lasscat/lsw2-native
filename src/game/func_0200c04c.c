/* Converted from lsw2-cpp (func_0200c04c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Fixed-point 12.12 vector with an inlined self-checked copy.
typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

// 0x28-byte element; the first loop below is its inlined constructor.
typedef struct {
    V3 scale; // 0x00
    u16 h0c;
    u16 h0e;
    u16 h10;
    u16 h12;
    s32 w14;
    u16 vals[5]; // 0x18, initialised by func_0201c778
    u8 b22;
    u8 b23;
    u8 b24;
    s8 b25;
    u16 pad;} Slot;

typedef struct {
    u8 d[56];} Blob;

typedef struct Actor {
    u8 base[0x1bc];
    Slot slots[12];
    Blob blobs[10];} Actor;

// Plain-name ROM functions; the derived constructor is spelled out as the calls it compiles to.

ds_ptr func_0200c04c(ds_ptr self_va, ds_ptr a1, s32 a2, ds_ptr a3, s32 a4) {
    ds_ptr s = self_va + 0x1bcu;
    Slot *sp;

    func_0200fe94(self_va, a1, a2, a3, a4);             /* 5th arg spilled at [sp,#0] */
    /* ldr r0,.L_0200c160; str r0,[r5,#0] */
    DS_FIELD_W(ds_ptr, self_va, 0u, DS_ADDR(data_020fce50));

    /* .L_0200c078: r7 = self+0x1bc .. < self+0x39c, step 0x28 */
    do {
        sp = DS_PTR(Slot, s);
        sp->scale.x = 0;
        sp->scale.y = 0;
        sp->scale.z = 0;
        sp->h0c = 0;
        sp->h0e = 0;
        sp->h10 = 0;
        func_0201c778(s + 0x18u);                       /* add r0,r7,#0x18; bl */
        s = s + 0x28u;
    } while (s < self_va + 0x39cu);

    /* .L_0200c0c4: 12 slots, r8 = self + i*0x28 */
    for (u32 i = 0; i < 12; i++) {
        sp = DS_PTR(Slot, self_va + 0x1bcu + (u32) i * 0x28u);
        sp->w14 = 0;
        sp->b25 = -1;
        sp->b22 = 0;
        sp->b23 = 0;
        V3 v;
        v.x = 0x1000;
        v.y = 0x1000;
        v.z = 0x1000;
        V3 *pv = &v; // FAKE: pointer local keeps the copy source in a register (loads via it, not sp)
        if (&sp->scale != pv) {
            sp->scale.x = pv->x;
            sp->scale.y = pv->y;
            sp->scale.z = pv->z;
        }
        sp->h12 = 0;
        sp->b24 = 0;
    }

    /* .L_0200c12c: 10 blobs at self+0x39c + j*0x38 */
    u32 off = 0;
    for (u32 i = 0; i < 10; i++) {
        func_0205e624(self_va + 0x39cu + off, 0, sizeof(Blob));
        off += (u32) sizeof(Blob);
    }

    func_0200c90c(self_va);                             /* mov r0,r5; bl */
    return self_va;                                     /* mov r0,r5 */
}
