/* Converted from lsw2-cpp (func_0201cdb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Manager1CDB8 to DS_VCALL */
/* Configuration block copied into a freshly created object (sp+4 frame). */

s32 func_0201cdb8(ds_ptr table, s32 key)
{
    s32 slot = func_0201cf04(table, key);
    if (slot == 0xffff) {
        slot = (s32) func_0201cf44(table);
        ds_ptr obj = func_0205e80c(0x1bcu, 3u, 4);
        if (obj != 0u) {
            /* Local Config block passed as a ds_ptr (was &cfg / host stack frame).
               Offsets/widths mirror the exact sp-relative stores of the ARM. */
            ds_ptr mark = ds_stack_mark();
            ds_ptr cfg = ds_stack_alloc(0x4cu);
            DS_FIELD_W(u32, cfg, 0x24u, 0u);       /* str r3,#0,[sp,#0x28] */
            DS_FIELD_W(u32, cfg, 0x28u, 0u);       /* [sp,#0x2c] */
            DS_FIELD_W(u32, cfg, 0x2cu, 0u);       /* [sp,#0x30] */
            DS_FIELD_W(u32, cfg, 0x30u, 0x1000u);  /* str lr,[sp,#0x34] */
            DS_FIELD_W(u32, cfg, 0x34u, 0x1000u);  /* [sp,#0x38] */
            DS_FIELD_W(u32, cfg, 0x38u, 0x1000u);  /* str lr,[sp,#0x3c] */
            DS_FIELD_W(u16, cfg, 0x3cu, 0u);       /* strh r3,[sp,#0x40] */
            DS_FIELD_W(u16, cfg, 0x3eu, 0u);       /* [sp,#0x42] */
            DS_FIELD_W(u16, cfg, 0x40u, 0u);       /* [sp,#0x44] */
            DS_FIELD_W(u8, cfg, 0x44u, 1u);        /* strb r1,#1,[sp,#0x48] */
            DS_FIELD_W(u8, cfg, 0x45u, 1u);        /* [sp,#0x49] */
            /* add ip,sp,#4 (cfg base); str ip,[sp,#0] -> 5th arg (ds_ptr as s32) */
            obj = func_0200ff50(obj, 4, key, 0, (s32) cfg);
            ds_stack_restore(mark);
        }
        /* mov r1,#0; str r0,[r5,r4,lsl#2] : table[slot] = obj (word) */
        DS_FIELD_W(s32, table, (u32) slot * 4u, (s32) obj);
        func_02001990(obj, 0);                    /* bl func_02001990(obj, 0) */

        /* ldr r0,=&data_027e02a4; ldr r2,=&data_021019f4; ldr r1,[r0,#0];
           mla r0,r1,#0x38,r2 -> mgr = data_021019f4 + G*0x38 */
        ds_ptr mgr = DS_ADDR(data_021019f4) + DS_GLOBAL(u32, data_027e02a4) * 0x38u;
        /* ldr r2,[mgr,#0] (vtable); ldr r1,[table,#slot*4] (obj value);
           ldr r2,[r2,#0xc] slot 0xc; blx r2 -> receiver mgr first */
        DS_VCALL(mgr, 0x0cu, void (*)(ds_ptr, ds_ptr),
                 mgr, DS_FIELD_R(ds_ptr, table, (u32) slot * 4u));
    }
    return slot;                                  /* mov r0,r4 */
}
