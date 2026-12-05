/* Converted from lsw2-cpp (func_0200fdd8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * Search the linked list held by the current entry table row for an entry
 * whose virtual slot 0x08 identifier equals `key`.  The row index is read from
 * data_027e02a4; the table base is data_021019f4 and each row is 0x38 bytes.
 */
ds_ptr func_0200fdd8(u32 key) {
    /* ldr r3,[r1,#0x0] ; mov r1,#0x38 ; mla r1,r3,r1,r2 */
    u32 index = DS_GLOBAL(u32, data_027e02a4);
    ds_ptr ent = DS_ADDR(data_021019f4) + index * 0x38u;
    /* ldr r4,[r1,#0x4] ; cmp r4,#0 ; beq return-0 */
    ds_ptr node = DS_FIELD_R(ds_ptr, ent, 0x4u);
    while (node != 0) {
        /* ldr r5,[r4,#0x0] ; mov r0,r5 */
        ds_ptr entry = DS_FIELD_R(ds_ptr, node, 0x0u);
        /* ldr r1,[r0,#0x0] ; ldr r1,[r1,#0x8] ; blx r1 ; cmp r6,r0 */
        u32 id = DS_VCALL(entry, 0x8u, u32 (*)(ds_ptr), entry);
        if (id == key) {
            return entry; /* moveq r0,r5 ; popeq */
        }
        /* ldr r4,[r4,#0x4] ; cmp r4,#0 ; bne loop */
        node = DS_FIELD_R(ds_ptr, node, 0x4u);
    }
    return 0; /* mov r0,#0 */
}
