/* Converted from lsw2-cpp (func_02028894) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Lowered decl-only C++ vtable class Tile to DS_VCALL (vtable slot 0x08). */

typedef struct Link28894 {
    u32 next; /* 0x00 */
    u32 prev; /* 0x04 */
} Link28894;

typedef struct Obj28894 {
    u32 base;       /* 0x00 */
    u32 index;      /* 0x04 */
    Link28894 link; /* 0x08 */
    u32 field10;
    u32 field14;
    u32 field18;
    u32 field1c;
} Obj28894;

typedef struct Global28894 {
    u8 pad[0xa90];
    ds_ptr field0a90; /* 0xa90 */
} Global28894;

ds_ptr func_02028894(ds_ptr self_va, u32 a1, u32 a2, s32 a3, u32 a4, u32 a5) {
    /* stm r4, {r1, r2}: *(self+0)=a1, *(self+4)=a2 */
    DS_FIELD_W(u32, self_va, 0x0, a1);
    DS_FIELD_W(u32, self_va, 0x4, a2);

    /* cmp r5,#0 / addne r5,r5,#4 ; a4 is the 5th arg ([sp,#0x20] after push) */
    u32 link_va = a4;
    if (link_va != 0u) {
        link_va += 4u;
    }

    /* add r1, r4, #0x8 -> &self->link */
    ds_ptr link_ptr = self_va + 0x8u;
    if (link_va == 0u) {
        /* streq r0,[r1,#0] / [r1,#4] */
        DS_FIELD_W(u32, link_ptr, 0x0, 0u);
        DS_FIELD_W(u32, link_ptr, 0x4, 0u);
    } else {
        /* str r5,[r1,#0] / ldr r0,[r5,#0] / str r0,[r1,#4] / str r1,[r5,#0] */
        DS_FIELD_W(u32, link_ptr, 0x0, link_va);
        DS_FIELD_W(u32, link_ptr, 0x4, DS_FIELD_R(u32, link_va, 0x0));
        DS_FIELD_W(u32, link_va, 0x0, link_ptr);
    }

    /* ldr r0,[sp,#0x24] (a5) / str fields / mov r0,#0 / #0x14 */
    DS_FIELD_W(u32, self_va, 0x10, a5);
    DS_FIELD_W(u32, self_va, 0x14, 0u);
    DS_FIELD_W(u32, self_va, 0x18, 0u);
    DS_FIELD_W(u32, self_va, 0x1c, 0x14u);

    /* lsl r3,#0x18 / asr r3,#0x18 -> (s8)a3 ; ldm r4,{r0,r2} ; bl func_0200c724 */
    func_0200c724(DS_FIELD_R(u32, self_va, 0x0), 0x152, DS_FIELD_R(u32, self_va, 0x4), (s8)a3);

    /* ldr r3,[r4,#0] / ldr r2,[r4,#4] / mov r0,#0x28 / mla r0,r2,r0,r3
     * ldr r7,[r0,#0x1d0] -> tile ; ldr r9,[r1,#0xa90] -> p */
    u32 addr = DS_FIELD_R(u32, self_va, 0x0) + DS_FIELD_R(u32, self_va, 0x4) * 0x28u;
    ds_ptr tile = DS_FIELD_R(ds_ptr, addr, 0x1d0);
    ds_ptr p = DS_FIELD_R(ds_ptr, DS_ADDR(data_020eb7b8), 0xa90);

    /* r8 = 0; r6 = r8 (5th vcall arg, always 0); r5 = 1
     * ldr ip,[r0,#0] / ldr ip,[ip,#8] / blx ip -> vtable slot 0x08, receiver = tile */
    for (s32 i = 0; i < 2; i++) {
        DS_VCALL(tile, 0x08u, void (*)(ds_ptr, ds_ptr, u32, u32, u32), tile, p, 1u, 1u, 0u);
        p += 0xau;
    }

    /* ldr r1,[r4,#0] / mov r0,#0x35 / bl func_020b95bc / str r0,[r4,#0x18] */
    DS_FIELD_W(u32, self_va, 0x18, func_020b95bc(0x35u, DS_FIELD_R(u32, self_va, 0x0)));
    /* mov r0, r4 */
    return self_va;
}
