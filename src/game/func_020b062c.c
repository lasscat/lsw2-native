/* Converted from lsw2-cpp (func_020b062c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: only the observed vtable slots are declared.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class DispatcherTile to DS_VCALL */
// The list is a byte array of four byte entries followed by the entry count;
// the count byte is at offset 0x340.

void func_020b062c(ds_ptr unused, ds_ptr list, ds_ptr limit_va) {
    DS_UNUSED(unused);
    /* mov r8,r1 (list); mov r7,r2 (limit_va);
       ldrb r2,[list,#0x340] -> count; ldrb r0,[limit_va,#0] -> limit */
    u8 count = DS_FIELD_R(u8, list, 0x340u);
    /* cmp r2,r0 / pophs -> count >= limit returns */
    if (count >= DS_FIELD_R(u8, limit_va, 0u)) {
        return;
    }
    u8 start = count;
    u32 bound = (u32) start + 0x18u;    /* add r5,r2,#0x18 */
    u32 start_off = (u32) start * 4u;   /* lsl r6,r2,#0x2 */

    while (count < DS_FIELD_R(u8, limit_va, 0u)) {
        u32 off = (u32) count * 4u;                 /* lsl r4,r2,#0x2 */
        u8 n = DS_FIELD_R(u8, list, off);           /* ldrb r1,[list,count<<2] */
        /* add r0,count,n; cmp r0,r5; ble .L_020b0688 */
        if ((u32) count + (u32) n > bound) {
            /* ldr r0,=&data_021092f4; ldr r0,[r0,#0] -> G; ldr r1,[r0,#0] vtable;
               ldr r1,[r1,#4] slot 0x4; blx r1 (r0=G) -> p */
            ds_ptr g = DS_GLOBAL(ds_ptr, data_021092f4);
            ds_ptr p = DS_VCALL(g, 0x4u, ds_ptr (*)(ds_ptr), g);
            DS_FIELD_W(u8, p, 0x6cu, 1u);           /* strb r1(#1),[p,#0x6c] */
            return;
        }
        /* The two arms are identical code in the original binary; the frozen
           ARM contains a separate blx r1 in each, so both slot-0x4 indirect
           calls are kept here rather than hoisted into one shared expression.
           ARM classifies the first as a vtable-relative vcall (vtable at +0)
           and the second as a direct function-pointer call at offset 0x98. */
        ds_ptr g2 = DS_GLOBAL(ds_ptr, data_021092f4);
        ds_ptr base = DS_VCALL(g2, 0x4u, ds_ptr (*)(ds_ptr), g2);
        u32 cur = (u32) DS_FIELD_R(u8, list, 0x340u);   /* ldrb r3,[list,#0x340] */
        if (n == 0x5cu) {
            /* r0 = base + cur*4 - start_off; r1 = list + off; r2 = n*4 */
            func_0205e6e0((s32) (base + cur * 4u - start_off),
                          (s32) (list + off), (s32) ((u32) n * 4u));
        } else {
            /* Second inlined copy: ldr r1,[vtable,#4] / blx r1 in the else arm. */
            ds_ptr g3 = DS_GLOBAL(ds_ptr, data_021092f4);
            ds_ptr vtable3 = DS_FIELD_R(ds_ptr, g3, 0u);
            ds_ptr fn3 = DS_FIELD_R(ds_ptr, vtable3, 4u);
            ds_ptr base2 = DS_ICALL(fn3, ds_ptr (*)(ds_ptr), g3);
            func_0205e6e0((s32) (base2 + cur * 4u - start_off),
                          (s32) (list + off), (s32) ((u32) n * 4u));
        }
        /* ldrb r1,[list,#0x340]; ldrb r0,[list,off]; add r1,r1,r0;
           strb r1,[list,#0x340] -> count = (u8)(count + n) */
        DS_FIELD_W(u8, list, 0x340u, (u8) (DS_FIELD_R(u8, list, 0x340u) + n));
        count = DS_FIELD_R(u8, list, 0x340u);
        /* ldrb r0,[limit_va,#0]; and r2,r1,#0xff; cmp; blo loop */
    }
}
