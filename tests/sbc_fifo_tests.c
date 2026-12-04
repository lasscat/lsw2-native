/*
 * lsw2-native: G3D SBC Dispatcher & GX FIFO Buffer/Flush Boundary Verification Suite.
 *
 * Verifies:
 *   1. G3d_RenderSBCCommands (0x01ffb350) + harmonized 2-arg SBC table handlers:
 *      - Slot 0 (func_01ffb658, NOP) with optional +0x0C callback
 *      - Slot 1 (func_01ffb680, RET) with optional +0x10 callback & RSFLAG_END (0x20)
 *      - Slot 4 (func_01ffbd40, MAT) record lookup, cache-skip vs FORCE, sub-table dispatch
 *      - Slot 5 (func_01ffbe94, SHP) -> real NNSi_G3dFuncSbc_SHP_InternalDefault + SendDL
 *      - RSFLAG_SKIP (0x40) cleared before every opcode and exact opt = cmd & 0xE0
 *   2. NNS_G3dGeBufferOP_N (0x01ffc45c) + NNS_G3dGeFlushBuffer (0x01ffc3d8) +
 *      MIi_CpuSend32 (0x020cf20c) + func_020cf27c (0x020cf27c) + func_0205e6e0 (0x0205e6e0):
 *      - Buffered path (num=0, num=3, exact capacity boundary 192 words; verifies op is NOT overwritten)
 *      - Overflow/full path (idx + 1 + num > 192 -> flushes buffered words, waits, then sends op + args)
 *      - Empty + busy path (idx == 0, busy == 1, num == 192 -> waits via func_01ffc438, then sends op + args)
 *      - Idle / direct path (busy == 0, idx == 0 -> no wait, writes op to 0x04000400 then MIi_CpuSend32, incl. num=0)
 *      - func_0205e6e0 aligned (func_020cf27c) and unaligned (MI_CpuCopy8) copies
 */
#include "ds_compat.h"
#include "game_protos.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_asserts = 0;

#define CHECK(cond)                                                         \
    do {                                                                    \
        g_asserts++;                                                        \
        if (!(cond)) {                                                      \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            exit(1);                                                        \
        }                                                                   \
    } while (0)

/* --------------------------------------------------------------------------
 * Trace & mock state for SBC and FIFO tests
 * -------------------------------------------------------------------------- */
static int    g_sbc_events[32];
static int    g_sbc_event_count = 0;
static u32    g_mat_seen_opt    = 0;
static ds_ptr g_mat_seen_rec    = 0;
static u32    g_mat_seen_idx    = 0;
static int    g_dl_calls        = 0;
static ds_ptr g_dl_seen_va      = 0;
static u32    g_dl_seen_size    = 0;

enum {
    SBC_EV_NOP_CB = 1,
    SBC_EV_MAT    = 2,
    SBC_EV_SHP_T1 = 3,
    SBC_EV_DL     = 4,
    SBC_EV_SHP_T2 = 5,
    SBC_EV_RET_CB = 6
};

static void record_sbc(int ev) {
    CHECK(g_sbc_event_count < 32);
    g_sbc_events[g_sbc_event_count++] = ev;
}

static void mock_nop_cb(ds_ptr rs_va) {
    CHECK((DS_FIELD_R(u32, rs_va, 0x08u) & 0x40u) == 0u);
    record_sbc(SBC_EV_NOP_CB);
}

static void mock_ret_cb(ds_ptr rs_va) {
    CHECK((DS_FIELD_R(u32, rs_va, 0x08u) & 0x20u) == 0u);
    record_sbc(SBC_EV_RET_CB);
}

static void mock_mat_internal(ds_ptr rs_va, u32 opt, ds_ptr rec_va, u32 idx) {
    CHECK((DS_FIELD_R(u32, rs_va, 0x08u) & 0x40u) == 0u);
    g_mat_seen_opt = opt;
    g_mat_seen_rec = rec_va;
    g_mat_seen_idx = idx;
    /* Record cached material id and set FLAG_CACHED (0x8) to test skip on next MAT. */
    DS_FIELD_W(u8, rs_va, 0xADu, (u8)idx);
    DS_FIELD_W(u32, rs_va, 0x08u, DS_FIELD_R(u32, rs_va, 0x08u) | 0x08u);
    record_sbc(SBC_EV_MAT);
}

static void mock_shp_cb(ds_ptr rs_va) {
    u8 timing = DS_FIELD_R(u8, rs_va, 0x91u);
    if (timing == 1u) {
        record_sbc(SBC_EV_SHP_T1);
        /* Advance callback timing to 2 so post-DL hook fires too. */
        DS_FIELD_W(u8, rs_va, 0x91u, 2u);
    } else if (timing == 2u) {
        record_sbc(SBC_EV_SHP_T2);
        DS_FIELD_W(u8, rs_va, 0x91u, 0u);
    }
}

void NNS_G3dGeSendDL(ds_ptr dl_va, u32 dl_size) {
    g_dl_calls     += 1;
    g_dl_seen_va    = dl_va;
    g_dl_seen_size  = dl_size;
    record_sbc(SBC_EV_DL);
}

/* Mock DMA-wait completion for deterministic single-thread FIFO busy/overflow tests. */
static int g_wait_calls = 0;
void func_01ffc438(void) {
    CHECK(DS_GLOBAL(s32, data_027e0e78) != 0);
    g_wait_calls += 1;
    /* Simulate DMA completion via real callback func_01ffc450. */
    func_01ffc450(DS_ADDR(data_027e0e78));
}

/* GXFIFO MMIO write capture (exact word order on 0x04000400). */
static u32 g_fifo_log[512];
static u32 g_fifo_count = 0u;

static void fifo_mmio_observer(u32 addr, u32 width, u32 val) {
    if (addr == DS_REG_GXFIFO) {
        CHECK(width == 4u);
        CHECK(g_fifo_count < 512u);
        g_fifo_log[g_fifo_count++] = val;
    }
}

/* --------------------------------------------------------------------------
 * Test 1: SBC Interpreter Trace (NOP -> MAT -> cached MAT skip -> SHP -> RET)
 * -------------------------------------------------------------------------- */
static void test_sbc_dispatcher_and_ret_trace(void) {
    ds_arena_reset();
    g_sbc_event_count = 0;
    g_dl_calls        = 0;

    /* Populate SBC handler table (0x02101498) slots 0, 1, 4, 5 and register native fns. */
    ds_register_fn(0x01FFB658u, (void *)func_01ffb658);
    ds_register_fn(0x01FFB680u, (void *)func_01ffb680);
    ds_register_fn(0x01FFBD40u, (void *)func_01ffbd40);
    ds_register_fn(0x01FFBE94u, (void *)func_01ffbe94);
    ds_register_fn(0x01FFB8F0u, (void *)mock_mat_internal);
    ds_register_fn(0x01FFBDC0u, (void *)NNSi_G3dFuncSbc_SHP_InternalDefault);

    ds_ptr *sbc_tab = DS_PTR(ds_ptr, DS_ADDR(data_02101498));
    sbc_tab[0]      = 0x01FFB658u;
    sbc_tab[1]      = 0x01FFB680u;
    sbc_tab[4]      = 0x01FFBD40u;
    sbc_tab[5]      = 0x01FFBE94u;

    /* Sub-tables for MAT (0x021013b8) and SHP (0x021013a8). */
    DS_PTR(ds_ptr, DS_ADDR(data_021013b8))[0] = 0x01FFB8F0u;
    DS_PTR(ds_ptr, DS_ADDR(data_021013a8))[0] = 0x01FFBDC0u;

    /* Guest callbacks for NOP (+0x0C), RET (+0x10), SHP (+0x20). */
    ds_ptr nop_cb_va = 0x020A3000u;
    ds_ptr ret_cb_va = 0x020A3010u;
    ds_ptr shp_cb_va = 0x020A3020u;
    ds_register_fn(nop_cb_va, (void *)mock_nop_cb);
    ds_register_fn(ret_cb_va, (void *)mock_ret_cb);
    ds_register_fn(shp_cb_va, (void *)mock_shp_cb);

    /* Construct MAT resource block at 0x02140000:
     *   list = base + 4, tbl_ofs at base+0x0A = 0x10 -> tbl = base + 0x14
     *   stride = 8 at tbl+0; entry[1] record offset at tbl + 8*1 + 4 = 0x40
     *   record at base + 0x40 has u16 tag = 0
     */
    ds_ptr mat_va = 0x02140000u;
    DS_FIELD_W(u16, mat_va, 0x0Au, 0x10u);
    DS_FIELD_W(u16, mat_va + 0x14u, 0x00u, 8u);
    DS_FIELD_W(u32, mat_va + 0x14u + 8u, 0x04u, 0x40u);
    DS_FIELD_W(u16, mat_va + 0x40u, 0x00u, 0u);

    /* Construct SHP resource block at 0x02141000:
     *   tbl_ofs at base+0x06 = 0x10 -> tbl = base + 0x10
     *   stride = 8 at tbl+0; entry[2] record offset at tbl + 8*2 + 4 = 0x60
     *   record at base + 0x60: u16 tag = 0, +0x08 dl_ofs = 0x20, +0x0C dl_size = 0x44
     */
    ds_ptr shp_va = 0x02141000u;
    DS_FIELD_W(u16, shp_va, 0x06u, 0x10u);
    DS_FIELD_W(u16, shp_va + 0x10u, 0x00u, 8u);
    DS_FIELD_W(u32, shp_va + 0x10u + 16u, 0x04u, 0x60u);
    DS_FIELD_W(u16, shp_va + 0x60u, 0x00u, 0u);
    DS_FIELD_W(u32, shp_va + 0x60u, 0x08u, 0x20u);
    DS_FIELD_W(u32, shp_va + 0x60u, 0x0Cu, 0x44u);

    /* SBC bytecode stream at 0x02142000:
     *   [0]: NOP (0) | opt 0x20
     *   [1..2]: MAT (4) | opt 0x40, idx=1          -> dispatches mock_mat_internal, sets cached=1
     *   [3..4]: MAT (4) | opt 0x60, idx=1          -> skipped because cached & !FORCE!
     *   [5..6]: SHP (5) | opt 0x80, idx=2          -> dispatches SHP_InternalDefault (timing 1 -> DL -> timing 2)
     *   [7]: RET (1) | opt 0xE0                    -> runs mock_ret_cb, sets RSFLAG_END (0x20)
     */
    ds_ptr sbc_va  = 0x02142000u;
    u8    *stream  = DS_PTR(u8, sbc_va);
    stream[0]      = 0x20u | 0u;
    stream[1]      = 0x40u | 4u;
    stream[2]      = 1u;
    stream[3]      = 0x60u | 4u;
    stream[4]      = 1u;
    stream[5]      = 0x80u | 5u;
    stream[6]      = 2u;
    stream[7]      = 0xE0u | 1u;

    /* RenderState (0x188 B) at 0x02143000. */
    ds_ptr rs_va = 0x02143000u;
    DS_FIELD_W(ds_ptr, rs_va, 0x00u, sbc_va);
    /* Start with RSFLAG_SKIP (0x40) set to verify loop clears it, and FLAG_REQUIRED (0x01) for SHP.
     * Note: MAT runs first with FLAG_FORCE=0x01? Wait: bit 0 is FLAG_FORCE for MAT and FLAG_REQUIRED for SHP!
     * Let's test cached MAT skip by starting with flag = 0x40 (neither FORCE nor CACHED) for MAT, and
     * having mock_mat_internal NOT set bit 0; then test SHP in a second pass with bit 0 set! */
    DS_FIELD_W(u32, rs_va, 0x08u, 0x40u);
    DS_FIELD_W(ds_ptr, rs_va, 0x0Cu, nop_cb_va);
    DS_FIELD_W(ds_ptr, rs_va, 0x10u, ret_cb_va);
    DS_FIELD_W(ds_ptr, rs_va, 0x20u, shp_cb_va);
    DS_FIELD_W(u8, rs_va, 0x91u, 1u); /* SHP callback timing = 1 */
    DS_FIELD_W(ds_ptr, rs_va, 0xD8u, mat_va);
    DS_FIELD_W(ds_ptr, rs_va, 0xDCu, shp_va);

    /* Pass 1: NOP -> MAT(1) -> MAT(1 skipped!) -> SHP(skipped, bit 0 clear) -> RET. */
    G3d_RenderSBCCommands(rs_va);

    CHECK(DS_FIELD_R(ds_ptr, rs_va, 0x00u) == sbc_va + 7u);
    CHECK((DS_FIELD_R(u32, rs_va, 0x08u) & 0x20u) == 0x20u);
    CHECK(g_mat_seen_opt == 0x40u);
    CHECK(g_mat_seen_rec == mat_va + 0x40u);
    CHECK(g_mat_seen_idx == 1u);
    CHECK(g_dl_calls == 0);
    CHECK(g_sbc_event_count == 3);
    CHECK(g_sbc_events[0] == SBC_EV_NOP_CB);
    CHECK(g_sbc_events[1] == SBC_EV_MAT);
    CHECK(g_sbc_events[2] == SBC_EV_RET_CB);

    /* Pass 2: Start at SHP with FLAG_REQUIRED (0x01) -> timing 1 -> SendDL -> timing 2 -> RET. */
    g_sbc_event_count = 0;
    DS_FIELD_W(ds_ptr, rs_va, 0x00u, sbc_va + 5u);
    DS_FIELD_W(u32, rs_va, 0x08u, 0x41u); /* RSFLAG_SKIP | FLAG_REQUIRED */
    DS_FIELD_W(u8, rs_va, 0x91u, 1u);

    G3d_RenderSBCCommands(rs_va);

    CHECK(DS_FIELD_R(ds_ptr, rs_va, 0x00u) == sbc_va + 7u);
    CHECK((DS_FIELD_R(u32, rs_va, 0x08u) & 0x20u) == 0x20u);
    CHECK(g_dl_calls == 1);
    CHECK(g_dl_seen_va == shp_va + 0x60u + 0x20u);
    CHECK(g_dl_seen_size == 0x44u);
    CHECK(g_sbc_event_count == 4);
    CHECK(g_sbc_events[0] == SBC_EV_SHP_T1);
    CHECK(g_sbc_events[1] == SBC_EV_DL);
    CHECK(g_sbc_events[2] == SBC_EV_SHP_T2);
    CHECK(g_sbc_events[3] == SBC_EV_RET_CB);
}

/* --------------------------------------------------------------------------
 * Test 2: GX FIFO BufferOP_N (buffered / full / empty+busy / idle) + Flush
 * -------------------------------------------------------------------------- */
static void test_fifo_buffer_flush_and_copy(void) {
    ds_arena_reset();
    ds_mmio_set_write_observer(fifo_mmio_observer);
    g_fifo_count = 0u;
    g_wait_calls = 0;

    ds_ptr buf_va  = 0x027E08CCu;
    ds_ptr args_va = 0x02150000u;
    DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer) = buf_va;
    DS_FIELD_W(u32, buf_va, 0x00u, 0u);

    /* Case A: Buffered path (busy = 1, num = 0 then num = 3).
     * Must NOT overwrite op word at data[old_idx] when copying params to data[old_idx + 1]! */
    DS_GLOBAL(s32, data_027e0e78) = 1;
    NNS_G3dGeBufferOP_N(0x00000011u, 0u, 0u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x00u) == 1u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x04u) == 0x00000011u);
    CHECK(g_fifo_count == 0u);

    *DS_PTR(u32, args_va + 0u) = 0xAAA11111u;
    *DS_PTR(u32, args_va + 4u) = 0xBBB22222u;
    *DS_PTR(u32, args_va + 8u) = 0xCCC33333u;
    NNS_G3dGeBufferOP_N(0x00000022u, args_va, 3u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x00u) == 5u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x04u) == 0x00000011u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x08u) == 0x00000022u); /* op preserved! */
    CHECK(DS_FIELD_R(u32, buf_va, 0x0Cu) == 0xAAA11111u); /* arg[0] at data[2] */
    CHECK(DS_FIELD_R(u32, buf_va, 0x10u) == 0xBBB22222u); /* arg[1] at data[3] */
    CHECK(DS_FIELD_R(u32, buf_va, 0x14u) == 0xCCC33333u); /* arg[2] at data[4] */
    CHECK(g_fifo_count == 0u);
    CHECK(g_wait_calls == 0);

    /* Case B: Exact capacity boundary (idx = 188, op + 3 args => 192 <= 0xC0 -> still buffered). */
    DS_FIELD_W(u32, buf_va, 0x00u, 188u);
    NNS_G3dGeBufferOP_N(0x00000033u, args_va, 3u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x00u) == 192u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x04u + 188u * 4u) == 0x00000033u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x04u + 189u * 4u) == 0xAAA11111u);
    CHECK(DS_FIELD_R(u32, buf_va, 0x04u + 191u * 4u) == 0xCCC33333u);
    CHECK(g_fifo_count == 0u);

    /* Case C: Full / overflow path (busy = 1, idx = 5, num = 188 -> 5+1+188=194 > 192).
     * Must flush the 5 buffered words (triggering busy wait once), reset idx=0,
     * then write op + 2 params straight to GXFIFO. */
    DS_FIELD_W(u32, buf_va, 0x00u, 5u);
    DS_GLOBAL(s32, data_027e0e78) = 1;
    *DS_PTR(u32, args_va + 0u) = 0x10101010u;
    *DS_PTR(u32, args_va + 4u) = 0x20202020u;
    /* Use idx=190, num=2 (190+1+2=193 > 192) with a clean 3-word buffer? Let's put idx=190 and
     * verify first 5 words + last 2 words + op + 2 args = 193 words sent! Better: fill 190 words. */
    for (u32 i = 0u; i < 190u; i++) {
        DS_FIELD_W(u32, buf_va, 0x04u + i * 4u, 0x50000000u + i);
    }
    DS_FIELD_W(u32, buf_va, 0x00u, 190u);
    NNS_G3dGeBufferOP_N(0x00000044u, args_va, 2u);
    CHECK(g_wait_calls == 1);
    CHECK(DS_GLOBAL(s32, data_027e0e78) == 0);
    CHECK(DS_FIELD_R(u32, buf_va, 0x00u) == 0u);
    CHECK(g_fifo_count == 193u);
    CHECK(g_fifo_log[0] == 0x50000000u);
    CHECK(g_fifo_log[189] == 0x50000000u + 189u);
    CHECK(g_fifo_log[190] == 0x00000044u);
    CHECK(g_fifo_log[191] == 0x10101010u);
    CHECK(g_fifo_log[192] == 0x20202020u);

    /* Case D: Empty + busy path (idx == 0, busy == 1, num = 192 -> 0+1+192=193 > 192).
     * Must NOT call FlushBuffer (idx == 0), MUST re-read busy flag and call func_01ffc438,
     * then write op + 192 params straight to GXFIFO. */
    g_fifo_count = 0u;
    g_wait_calls = 0;
    DS_GLOBAL(s32, data_027e0e78) = 1;
    DS_FIELD_W(u32, buf_va, 0x00u, 0u);
    for (u32 i = 0u; i < 192u; i++) {
        *DS_PTR(u32, args_va + i * 4u) = 0x70000000u + i;
    }
    NNS_G3dGeBufferOP_N(0x00000055u, args_va, 192u);
    CHECK(g_wait_calls == 1);
    CHECK(DS_GLOBAL(s32, data_027e0e78) == 0);
    CHECK(g_fifo_count == 193u);
    CHECK(g_fifo_log[0] == 0x00000055u);
    CHECK(g_fifo_log[1] == 0x70000000u);
    CHECK(g_fifo_log[192] == 0x70000000u + 191u);

    /* Case E: Idle / direct path (busy == 0, idx == 0, num == 0 then num == 2).
     * Zero waits; MIi_CpuSend32 sends 0 words when num == 0. */
    g_fifo_count = 0u;
    g_wait_calls = 0;
    NNS_G3dGeBufferOP_N(0x00000066u, args_va, 0u);
    CHECK(g_wait_calls == 0);
    CHECK(g_fifo_count == 1u);
    CHECK(g_fifo_log[0] == 0x00000066u);

    NNS_G3dGeBufferOP_N(0x00000077u, args_va, 2u);
    CHECK(g_wait_calls == 0);
    CHECK(g_fifo_count == 4u);
    CHECK(g_fifo_log[1] == 0x00000077u);
    CHECK(g_fifo_log[2] == 0x70000000u);
    CHECK(g_fifo_log[3] == 0x70000001u);

    /* Case F: func_0205e6e0 aligned (func_020cf27c) and unaligned (MI_CpuCopy8) paths. */
    ds_ptr src_va = 0x02160000u;
    ds_ptr dst_va = 0x02161000u;
    for (u32 i = 0u; i < 40u; i++) {
        *DS_PTR(u8, src_va + i) = (u8)(0xA0u + i);
    }
    CHECK(func_0205e6e0((s32)dst_va, (s32)src_va, 36) == (s32)dst_va);
    CHECK(memcmp(DS_PTR(u8, dst_va), DS_PTR(u8, src_va), 36) == 0);
    CHECK(*DS_PTR(u8, dst_va + 36u) == 0u);

    CHECK(func_0205e6e0((s32)(dst_va + 1u), (s32)(src_va + 1u), 13) == (s32)(dst_va + 1u));
    CHECK(memcmp(DS_PTR(u8, dst_va + 1u), DS_PTR(u8, src_va + 1u), 13) == 0);
}

int main(void) {
    ds_arena_init();
    test_sbc_dispatcher_and_ret_trace();
    test_fifo_buffer_flush_and_copy();
    ds_arena_shutdown();
    printf("ALL SBC & FIFO TESTS PASSED (%d assertions)\n", g_asserts);
    return 0;
}
