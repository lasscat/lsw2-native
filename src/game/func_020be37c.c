/* Converted from lsw2-cpp (func_020be37c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_020be37c(ds_ptr src_va) {
    u16 type = DS_FIELD_R(u16, src_va, 0x0);
    ds_ptr node_va = 0u;

    /* ldrh r4,[r6]; cmp r4,#10; addls pc,pc,r4,lsl #2 -> jump table 0..10,
     * type > 10 goes straight to the shared tail at 0x29c. */
    switch (type) {
    case 0: /* 0x44: alloc 0x18, vt data_021011a4, clear +0x14 */
        node_va = func_0205e80c(0x18u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_021011a4));
            DS_FIELD_W(s32, node_va, 0x14, 0);
        }
        break;
    case 1: /* 0x74: alloc 0x18, vt data_021012ac, clear +0x14 */
        node_va = func_0205e80c(0x18u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_021012ac));
            DS_FIELD_W(s32, node_va, 0x14, 0);
        }
        break;
    case 2: /* 0xa4: alloc 0x18, vt data_02101264, clear +0x14 */
        node_va = func_0205e80c(0x18u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_02101264));
            DS_FIELD_W(s32, node_va, 0x14, 0);
        }
        break;
    case 3: /* 0xd4: alloc 0x24, vt data_02101204, clear +0x14..+0x20 */
        node_va = func_0205e80c(0x24u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_02101204));
            DS_FIELD_W(s32, node_va, 0x14, 0);
            DS_FIELD_W(s32, node_va, 0x18, 0);
            DS_FIELD_W(s32, node_va, 0x1c, 0);
            DS_FIELD_W(s32, node_va, 0x20, 0);
        }
        break;
    case 4: /* 0x110: alloc 0x18, vt data_021011ec, clear +0x14 */
        node_va = func_0205e80c(0x18u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_021011ec));
            DS_FIELD_W(s32, node_va, 0x14, 0);
        }
        break;
    case 5: /* 0x140: alloc 0x24, vt data_021011bc, clear +0x14..+0x20 */
        node_va = func_0205e80c(0x24u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_021011bc));
            DS_FIELD_W(s32, node_va, 0x14, 0);
            DS_FIELD_W(s32, node_va, 0x18, 0);
            DS_FIELD_W(s32, node_va, 0x1c, 0);
            DS_FIELD_W(s32, node_va, 0x20, 0);
        }
        break;
    case 6: /* 0x17c: alloc 0x2c, vt data_0210121c, clear +0x20/+0x24/+0x28 */
        node_va = func_0205e80c(0x2cu, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_0210121c));
            DS_FIELD_W(s32, node_va, 0x20, 0);
            DS_FIELD_W(s32, node_va, 0x24, 0);
            DS_FIELD_W(s32, node_va, 0x28, 0);
        }
        break;
    case 7: /* 0x1b4: alloc 0x28, vt data_02101234, clear +0x14..+0x20 */
        node_va = func_0205e80c(0x28u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_02101234));
            DS_FIELD_W(s32, node_va, 0x14, 0);
            DS_FIELD_W(s32, node_va, 0x18, 0);
            DS_FIELD_W(s32, node_va, 0x1c, 0);
            DS_FIELD_W(s32, node_va, 0x20, 0);
        }
        break;
    case 8: /* 0x1f0: alloc 0x2c, base vt data_02101234, clears, then derived vt data_0210124c */
        node_va = func_0205e80c(0x2cu, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_02101234));
            DS_FIELD_W(s32, node_va, 0x14, 0);
            DS_FIELD_W(s32, node_va, 0x18, 0);
            DS_FIELD_W(s32, node_va, 0x1c, 0);
            DS_FIELD_W(s32, node_va, 0x20, 0);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_0210124c));
        }
        break;
    case 9: /* 0x234: alloc 0x1c, base vt data_021012ac, clear +0x14, derived vt data_02101294, clear +0x18 */
        node_va = func_0205e80c(0x1cu, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_021012ac));
            DS_FIELD_W(s32, node_va, 0x14, 0);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_02101294));
            DS_FIELD_W(s32, node_va, 0x18, 0);
        }
        break;
    case 10: /* 0x270: alloc 0x18, vt data_0210127c, clear +0x14 */
        node_va = func_0205e80c(0x18u, 3u, 4);
        if (node_va != 0u) {
            func_020bdfa8(node_va);
            DS_FIELD_W(ds_ptr, node_va, 0x0, DS_ADDR(data_0210127c));
            DS_FIELD_W(s32, node_va, 0x14, 0);
        }
        break;
    }

    /* Shared tail at 0x29c (reached with node_va == 0 on alloc failure/default):
     * str r4,[r5,#4]  -> type tag (ldrh, zero-extended) at node+0x04
     * ldr r2,[r0]; mov r1,r6; ldr r2,[r2,#12]; blx r2 -> vtable slot 0x0c,
     *   receiver node_va first, one ds_ptr argument src_va.
     * mov r0,r5 -> return node_va. */
    DS_FIELD_W(s32, node_va, 0x4, (s32)type);
    DS_VCALL(node_va, 0x0cu, void (*)(ds_ptr, ds_ptr), node_va, src_va);
    return node_va;
}
