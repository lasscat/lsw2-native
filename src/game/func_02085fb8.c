/* Converted from lsw2-cpp (func_02085fb8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02085fb8 (460 bytes).
 *
 * Serialises one object (arg0) into the message stream that is managed by the
 * global state block data_02104364.  arg1 selects the slot the object belongs
 * to; it is the index into the slot arrays DS_ADDR(data_0210436f) and DS_ADDR(data_02104374) and
 * the index of the 12 byte record of DS_GLOBAL(s32, data_02104388).
 *
 * The read side of the same data is func_02085e88, which uses the matching
 * read helpers (func_02063118) instead of the write helpers (func_020632b4)
 * used here.
 */

s32 game_save_store_slot(s32 arg0, u8 arg1) {
    ds_ptr mark;
    ds_ptr buf_va;
    ds_ptr magic_va;
    s32 k;
    u32 b0;
    u32 rec_va;

    /* ARM reserves sp-0xc: magic at sp+0x0, buf[2] at sp+0x4. These two
     * locals are passed as 32-bit DS addresses, so allocate them in the
     * DS scratch arena and restore before every return. */
    mark     = ds_stack_mark();
    buf_va   = ds_stack_alloc(2u * (u32)sizeof(u32));
    magic_va = ds_stack_alloc((u32)sizeof(u32));

    DS_GLOBAL(s32, data_027e02a8) |= 0x100;

    /* ldrb r2,[data_021027f8,#0x2a]; add r3,r5,#4; mla r0,r2,#0xc,r3 */
    rec_va = (u32) DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 12u + (u32) arg0 + 4u;
    /* str r0,[r1, r4, lsl #0x2] : explicit stride-4 slot indexing. */
    DS_FIELD_W(u32, DS_ADDR(data_02104374), (u32) arg1 << 2, (u32) game_save_get_studs(rec_va));
    game_save_update_completion_percent((u32) arg0);
    /* ldrb r1,[arg0,#0x455f]; strb r1,[data_0210436f, arg1] (byte width). */
    DS_FIELD_W(u8, DS_ADDR(data_0210436f), (u32) arg1, DS_FIELD_R(u8, (u32) arg0, 0x455F));
    if (game_save_sync_header() == 0) {
        ds_stack_restore(mark);
        return 0;
    }
    game_save_begin_stream(arg1);
    /* mla r1,r4,#0xc,data_02104388 */
    game_save_write_slot_record((u32) arg0, (u32) arg1 * 12u + DS_ADDR(data_02104388));
    /* ARM reloads the byte at +0x2a here rather than reusing the earlier
     * computed address, so recompute it in the same order. */
    func_0208f0c8((s32) ((u32) DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2A) * 12u + (u32) arg0 + 4u));
    func_0208c820(arg0 + 0x34);
    game_save_stream_write(arg0 + 0x52, 0x12);
    for (k = 0; k < 2; k++) {
        DS_FIELD_W(u32, buf_va, (u32) k << 2, 0);
    }
    /* r0 = &buf (sp+0x4); r1 = arg0+0x4488; r2 = 8. */
    func_0205e6e0((s32) buf_va, arg0 + 0x4488, 8);
    /* ldr r1,[sp,#0x4]; bic r1,#0x800; bic r2,r1,#0x400; str r2,[sp,#0x4]. */
    b0 = DS_FIELD_R(u32, buf_va, 0);
    DS_FIELD_W(u32, buf_va, 0, (b0 & ~(u32) 0x800) & ~(u32) 0x400);
    game_save_stream_write((s32) buf_va, 8);
    game_save_stream_write(arg0 + 0x44CC, 0xD);
    game_save_stream_write(arg0 + 0x44DC, 0xD);
    game_save_stream_write(arg0 + 0x44EC, 0x20);
    game_save_stream_write(arg0 + 0x450C, 5);
    game_save_stream_write(arg0 + 0x4514, 4);
    game_save_stream_write(arg0 + 0x4518, 4);
    game_save_stream_write(arg0 + 0x451C, 3);
    game_save_stream_write(arg0 + 0x4520, 3);
    /* ldr r1,0x075bcd15; str r1,[sp,#0x0]; mov r1,#4; bl func_020632b4 */
    DS_FIELD_W(u32, magic_va, 0, 0x075BCD15u);
    game_save_stream_write((s32) magic_va, 4);
    game_save_finalize_stream((u32) arg1);
    k = game_save_commit_slot(arg1) ? 1 : 0;
    ds_stack_restore(mark);
    return k;
}
