/* Converted from lsw2-cpp (func_020462b8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

// Partial interface: unknown virtuals retain their observed vtable slots.
// Declarations only: the original vtable remains in the ROM data.
/* Lowered decl-only C++ vtable class Obj to DS_VCALL */

/* data_020f6bac holds 0x24-byte entries (u8 value at +0). */

s32 func_020462b8(ds_ptr arg0, s32 arg1, s32 arg2)
{
    if (arg1 != 0xb) {                       /* cmp r1,#0xb / bne .L_02046384 */
        return 0;
    }
    /* ldr r6,[arg0,#4] -> obj; ldrb r0,[obj,#0x6bb] -> kind; ldrb r5,[obj,#0x6c3] -> idx */
    ds_ptr obj = DS_FIELD_R(ds_ptr, arg0, 0x4u);
    u8 kind = DS_FIELD_R(u8, obj, 0x6BBu);
    u8 idx = DS_FIELD_R(u8, obj, 0x6C3u);
    /* cmp r0,#0x54 / blo else; cmp r0,#0x63 / bhi else */
    if (kind >= 0x54 && kind <= 0x63) {
        /* ldr r4,[arg0,#0x14] -> link; ldr r0,[obj,#0x30] -> part */
        ds_ptr link = DS_FIELD_R(ds_ptr, arg0, 0x14u);
        ds_ptr part = DS_FIELD_R(ds_ptr, obj, 0x30u);
        if (link != 0u) {                    /* cmp r4,#0 / subne r4,r4,#4 */
            link = link - 4u;
        }
        /* cmp r0,#0 / addne r7,r0,#4; addeq r7,r6,#0xb0 (flags from cmp part) */
        ds_ptr sub;
        if (part != 0u) {
            sub = part + 4u;
        } else {
            sub = obj + 0xB0u;
        }
        /* ldr r1,[obj,#0] (vtable); ldr r1,[r1,#0x44] slot 0x44; blx r1 (r0=obj) */
        s32 vret = DS_VCALL(obj, 0x44u, s32 (*)(ds_ptr), obj);
        /* ldrb r2,[obj,#0x5da] -> byte_5da; mul r6,idx,#0x24 -> off */
        u8 byte_5da = DS_FIELD_R(u8, obj, 0x5DAu);
        u32 off = (u32)idx * 0x24u;
        /* ldrb r1,[data_020f6bac + off] -> table_byte */
        u8 table_byte = DS_FIELD_R(u8, DS_ADDR(data_020f6bac), off);
        /* stm sp,{r2,r7}: [sp]=byte_5da, [sp+4]=sub; str r4,[sp,#8]: link;
           str #0,[sp,#c]; mov r3,r0: vret -> func_02010c6c */
        func_02010c6c(obj, (s32)table_byte, 0, vret,
                      (s32)byte_5da, sub, link, 0u);
    } else {
        /* mul r2,idx,#0x24; ldrb r1,[data_020f6bac+off] -> table_byte */
        ds_ptr link = DS_FIELD_R(ds_ptr, arg0, 0x14u);
        if (link != 0u) {                    /* cmp r4,#0 / subne r4,r4,#4 */
            link = link - 4u;
        }
        u8 table_byte = DS_FIELD_R(u8, DS_ADDR(data_020f6bac), (u32)idx * 0x24u);
        /* bl func_02005854(obj, byte, 0, arg2, link) */
        func_02005854(obj, table_byte, 0, arg2, (s32)link);
    }
    return 1;                                /* mov r0,#1 */
}
