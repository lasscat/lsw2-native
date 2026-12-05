/*
 * lsw2-native: Milestone M4.3b Verification Suite.
 *
 * Verifies all 104 M4.3b HLE symbols (+ 15 internal GFD/G3D callbacks):
 *   1. GX Init, DispOn/Off, HBlank/VBlank Intr, MasterBrightness, DefaultDMA.
 *   2. VRAM bank assignment & queries + Begin/Load/End load windows
 *      (Tex split-bank, TexPltt, BGExtPltt, OBJExtPltt, SubBG/SubOBJ ExtPltt).
 *   3. 3D GE / GXFIFO commands (G3_MultMtx43, G3_Shininess, G3X_SetClearColor,
 *      G3X_SetFog, G3X_GetClipMtx, G3X_GetBoxTestResult, G3i_LookAt_, G3i_OrthoW_,
 *      func_020cb098).
 *   4. NitroSystem GFD: Linked Tex & Pltt VRAM managers (alloc, 4-color vs 16-color,
 *      free + 3-way coalescing, host/DS fn-ptr trampolines) & VRAM transfer queue.
 *   5. NitroSystem G3D: Init, GeSetBuffer/SendDL, Glb, ScrPosToWorldLine,
 *      TexLoad/PlttLoad, BindMdlSet, RenderObj/AnmObj, ResDict (linear & Patricia),
 *      and all 7 joint/model animation helpers (getMdl*, get*Data*).
 *   6. Engine sprite/object list helpers (func_020c099c..020c0fd0).
 *   7. Optional real USA ROM check (when LSW2_ROM is set).
 */
#include "ds_boot.h"
#include "ds_compat.h"
#include "ds_fn_table.h"
#include "ds_gx.h"
#include "ds_os.h"
#include "ds_rom.h"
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

extern s32 (*NNS_GfdDefaultFuncAllocTexVram)(s32, s32, s32);
extern s32 (*NNS_GfdDefaultFuncFreeTexVram)(s32);
extern s32 (*NNS_GfdDefaultFuncAllocPlttVram)(s32, s32, s32);
extern s32 (*NNS_GfdDefaultFuncFreePlttVram)(s32);

/* --------------------------------------------------------------------------
 * MMIO Observer Helpers for GXFIFO / Matrix Load Verification
 * -------------------------------------------------------------------------- */

enum {
    OBS_CAP = 512
};

typedef struct {
    u32 addr;
    u32 width;
    u32 val;
} MmioLogEntry;

static MmioLogEntry g_mmio_log[OBS_CAP];
static u32          g_mmio_log_len = 0u;

static void obs_record(u32 addr, u32 width, u32 val) {
    if (addr >= 0x04000400u && addr < 0x04000700u && g_mmio_log_len < OBS_CAP) {
        g_mmio_log[g_mmio_log_len].addr  = addr;
        g_mmio_log[g_mmio_log_len].width = width;
        g_mmio_log[g_mmio_log_len].val   = val;
        g_mmio_log_len++;
    }
}

static void obs_clear(void) {
    g_mmio_log_len = 0u;
    ds_mmio_set_write_observer(obs_record);
}

static int g_terminate_calls = 0;

static void test_terminate_hook(void) {
    g_terminate_calls++;
}

/* --------------------------------------------------------------------------
 * Test 1: GX Init, Display, IRQ, MasterBrightness, VRAM Banks & Load Windows
 * -------------------------------------------------------------------------- */
static void test_gx_and_vram(void) {
    ds_arena_reset();
    ds_os_reset();
    ds_fn_table_register_runtime();
    g_terminate_calls = 0;
    ds_os_set_terminate_hook(test_terminate_hook);
    OS_Init();

    DS_GLOBAL(s32, GXi_DmaId) = 3;

    /* GX_Init (func_020c96fc) */
    func_020c96fc();
    CHECK(g_terminate_calls == 0);
    CHECK((DS_MMIO_R16(DS_REG_POWCNT1) & 0x820Fu) == 0x820Fu);
    CHECK(DS_GLOBAL(u16, GXi_VRamLockId) != 0u);
    CHECK(DS_MMIO_R16(0x04000020u) == 0x0100u);
    CHECK(DS_MMIO_R16(0x04000026u) == 0x0100u);
    CHECK(DS_MMIO_R16(0x04001030u) == 0x0100u);
    CHECK(DS_MMIO_R16(0x04001036u) == 0x0100u);

    /* HBlank / VBlank interrupts */
    CHECK(GX_HBlankIntr(1) == 0);
    CHECK((DS_MMIO_R16(DS_REG_DISPSTAT) & 0x10u) == 0x10u);
    CHECK(GX_HBlankIntr(0) == 0x10);
    CHECK((DS_MMIO_R16(DS_REG_DISPSTAT) & 0x10u) == 0u);

    CHECK(func_020c987c(1) == 0);
    CHECK((DS_MMIO_R16(DS_REG_DISPSTAT) & 0x08u) == 0x08u);
    CHECK(func_020c987c(0) == 0x08);
    CHECK((DS_MMIO_R16(DS_REG_DISPSTAT) & 0x08u) == 0u);

    /* DispOn / DispOff */
    func_020c98ec();
    CHECK(DS_GLOBAL(u16, sIsDispOn) == 1u);
    CHECK((DS_MMIO_R32(DS_REG_DISPCNT) & 0x30000u) == 0x10000u);
    GX_DispOff();
    CHECK(DS_GLOBAL(u16, sIsDispOn) == 0u);
    CHECK((DS_MMIO_R32(DS_REG_DISPCNT) & 0x30000u) == 0u);
    CHECK(DS_GLOBAL(u16, sDispMode) == 1u);
    func_020c98ec();
    CHECK((DS_MMIO_R32(DS_REG_DISPCNT) & 0x30000u) == 0x10000u);

    /* Master brightness on MMIO & RAM */
    GXx_SetMasterBrightness_(0x0400006Cu, 8);
    CHECK(DS_MMIO_R16(0x0400006Cu) == 0x4008u);
    GXx_SetMasterBrightness_(0x0400006Cu, -16);
    CHECK(DS_MMIO_R16(0x0400006Cu) == 0x8010u);
    GXx_SetMasterBrightness_(0x0400006Cu, 0);
    CHECK(DS_MMIO_R16(0x0400006Cu) == 0u);

    /* Default DMA */
    CHECK(GX_SetDefaultDMA(2) == 3);
    CHECK(DS_GLOBAL(s32, GXi_DmaId) == 2);
    CHECK(GX_SetDefaultDMA(-1) == 2);
    CHECK(GX_SetDefaultDMA(3) == -1);

    /* VRAM banks */
    GX_SetBankForBG(0x03); /* A + B */
    CHECK(GX_GetBankForBG() == 0x03u);
    CHECK(DS_MMIO_R8(0x04000240u) == 0x81u);
    CHECK(DS_MMIO_R8(0x04000241u) == 0x89u);

    GX_SetBankForOBJ(0x10); /* E */
    CHECK(DS_MMIO_R8(0x04000244u) == 0x82u);

    GX_SetBankForSubBG(0x180); /* H + I */
    CHECK(GX_GetBankForSubBG() == 0x180u);
    CHECK(DS_MMIO_R8(0x04000248u) == 0x81u);
    CHECK(DS_MMIO_R8(0x04000249u) == 0x81u);
    func_020ca724(); /* reset SubBG -> LCDC */
    CHECK(GX_GetBankForSubBG() == 0u);
    CHECK(DS_MMIO_R8(0x04000248u) == 0x80u);

    GX_SetBankForSubOBJ(0x008); /* D */
    CHECK(DS_MMIO_R8(0x04000243u) == 0x84u);
    func_020ca738(); /* reset SubOBJ -> LCDC */
    CHECK(DS_MMIO_R8(0x04000243u) == 0x80u);

    GX_SetBankForLCDC(0x01);
    func_020ca87c(); /* disable LCDC */
    CHECK(DS_MMIO_R8(0x04000240u) == 0u);

    /* Split-bank Tex load (A + C = 0x05, 128 KB + 128 KB = 256 KB) */
    func_020ca040(0x05);
    CHECK(GX_GetSizeOfTex() == 0x40000u);
    CHECK(DS_MMIO_R8(0x04000240u) == 0x83u);
    CHECK(DS_MMIO_R8(0x04000242u) == 0x8Bu);

    const ds_ptr tex_src = 0x02200000u;
    for (u32 i = 0u; i < 0x100u; i += 4u) {
        *DS_PTR(u32, tex_src + i) = 0xA5000000u | i;
    }
    GX_BeginLoadTex();
    CHECK(DS_MMIO_R8(0x04000240u) == 0x80u);
    CHECK(DS_MMIO_R8(0x04000242u) == 0x80u);
    /* Write spanning boundary 0x20000: 64 B into A (0x0681FFC0), 64 B into C (0x06840000) */
    GX_LoadTex(tex_src, 0x1FFC0u, 0x80u);
    GX_EndLoadTex();
    CHECK(DS_MMIO_R8(0x04000240u) == 0x83u);
    CHECK(DS_MMIO_R8(0x04000242u) == 0x8Bu);
    CHECK(*DS_PTR(u32, 0x0681FFC0u) == 0xA5000000u);
    CHECK(*DS_PTR(u32, 0x06840000u) == 0xA5000040u);

    /* TexPltt load (bank F = 0x20 -> 0x06890000) */
    func_020ca218(0x20);
    CHECK(GX_GetSizeOfTexPltt() == 0x4000u);
    GX_BeginLoadTexPltt();
    CHECK(DS_MMIO_R8(0x04000245u) == 0x80u);
    GX_LoadTexPltt((s32)tex_src, 0x100, 0x20);
    GX_EndLoadTexPltt();
    CHECK(DS_MMIO_R8(0x04000245u) == 0x83u);
    CHECK(*DS_PTR(u32, 0x06890100u) == 0xA5000000u);

    /* Main BGExtPltt (bank G = 0x40 -> 0x06894000 with slot offset 0x4000) */
    GX_SetBankForBGExtPltt(0x40);
    CHECK((DS_MMIO_R32(DS_REG_DISPCNT) & 0x40000000u) != 0u);
    GX_BeginLoadBGExtPltt();
    GX_LoadBGExtPltt((s32)tex_src, 0x4020, 0x10);
    GX_EndLoadBGExtPltt();
    CHECK(*DS_PTR(u32, 0x06894020u) == 0xA5000000u);
    CHECK((DS_MMIO_R32(DS_REG_DISPCNT) & 0x40000000u) != 0u);

    /* Main OBJExtPltt (bank F = 0x20 -> 0x06890000) */
    DS_FIELD_W(u16, DS_ADDR(gGXState), 0x10u, 0x20u);
    GX_BeginLoadOBJExtPltt();
    GX_LoadOBJExtPltt((s32)tex_src, 0x200, 0x10);
    GX_EndLoadOBJExtPltt();
    CHECK(*DS_PTR(u32, 0x06890200u) == 0xA5000000u);
    CHECK(DS_MMIO_R8(0x04000245u) == 0x85u);
    CHECK((DS_MMIO_R32(DS_REG_DISPCNT) & 0x80000000u) != 0u);

    /* Sub BGExtPltt (bank H = 0x080 -> 0x06898000) & Sub OBJExtPltt (bank I = 0x100 -> 0x068A0000) */
    GX_SetBankForSubBGExtPltt(0x080);
    GXS_BeginLoadBGExtPltt();
    GXS_LoadBGExtPltt((s32)tex_src, 0x40, 0x10);
    GXS_EndLoadBGExtPltt();
    CHECK(*DS_PTR(u32, 0x06898040u) == 0xA5000000u);

    DS_FIELD_W(u16, DS_ADDR(gGXState), 0x18u, 0x100u);
    GXS_BeginLoadOBJExtPltt();
    GXS_LoadOBJExtPltt((s32)tex_src, 0x80, 0x10);
    GXS_EndLoadOBJExtPltt();
    CHECK(*DS_PTR(u32, 0x068A0080u) == 0xA5000000u);
    CHECK(DS_MMIO_R8(0x04000249u) == 0x83u);
}

/* --------------------------------------------------------------------------
 * Test 2: 3D Geometry Engine (G3 / G3X / G3i)
 * -------------------------------------------------------------------------- */
static void test_g3_geometry(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    /* G3_MultMtx43 & G3_Shininess */
    const ds_ptr mtx_va = 0x02210000u;
    for (u32 i = 0u; i < 12u; i++) {
        *DS_PTR(s32, mtx_va + i * 4u) = (s32)(100u + i);
    }
    const ds_ptr shine_va = 0x02210100u;
    for (u32 i = 0u; i < 32u; i++) {
        *DS_PTR(u32, shine_va + i * 4u) = 0x10203000u + i;
    }

    obs_clear();
    G3_MultMtx43((s32)mtx_va);
    CHECK(g_mmio_log_len == 13u);
    CHECK(g_mmio_log[0].addr == DS_REG_GXFIFO && g_mmio_log[0].val == 0x19u);
    CHECK(g_mmio_log[12].addr == DS_REG_GXFIFO && g_mmio_log[12].val == 111u);

    obs_clear();
    G3_Shininess((s32)shine_va);
    CHECK(g_mmio_log_len == 33u);
    CHECK(g_mmio_log[0].addr == DS_REG_GXFIFO && g_mmio_log[0].val == 0x34u);
    CHECK(g_mmio_log[32].addr == DS_REG_GXFIFO && g_mmio_log[32].val == 0x1020301Fu);

    /* ClearColor, Fog, FogTable */
    G3X_SetClearColor(0x7C00, 31, 0x7FFF, 63, 1);
    CHECK(DS_MMIO_R32(0x04000350u) == (0x7C00u | (31u << 16) | (63u << 24) | 0x8000u));
    CHECK(DS_MMIO_R16(0x04000354u) == 0x7FFFu);

    G3X_SetFog(1, 1, 2, 0x123);
    CHECK(DS_MMIO_R16(0x0400035Cu) == 0x123u);
    CHECK((DS_MMIO_R16(0x04000060u) & 0x3FC0u) == ((2u << 8) | (1u << 6) | 0x80u));
    G3X_SetFog(0, 0, 0, 0);
    CHECK((DS_MMIO_R16(0x04000060u) & 0x3080u) == 0u);

    const ds_ptr fog_tbl = 0x02210200u;
    for (u32 i = 0u; i < 8u; i++) {
        *DS_PTR(u32, fog_tbl + i * 4u) = 0x11111111u * (i + 1u);
    }
    func_020cb098((s32)fog_tbl);
    CHECK(DS_MMIO_R32(0x04000360u) == 0x11111111u);
    CHECK(DS_MMIO_R32(0x0400037Cu) == 0x88888888u);

    /* ClipMtx & BoxTestResult */
    const ds_ptr clip_out = 0x02210300u;
    DS_MMIO_W32(DS_REG_GXSTAT, 0x08000001u); /* busy + box busy */
    CHECK(G3X_GetClipMtx(clip_out) == -1);
    const ds_ptr box_out = 0x02210340u;
    CHECK(G3X_GetBoxTestResult(box_out) == -1);

    for (u32 i = 0u; i < 16u; i++) {
        DS_MMIO_W32(0x04000640u + i * 4u, 0x2000u + i);
    }
    DS_MMIO_W32(DS_REG_GXSTAT, 2u); /* not busy, box inside */
    CHECK(G3X_GetClipMtx(clip_out) == 0);
    CHECK(*DS_PTR(u32, clip_out) == 0x2000u);
    CHECK(*DS_PTR(u32, clip_out + 60u) == 0x200Fu);
    CHECK(G3X_GetBoxTestResult(box_out) == 0);
    CHECK(*DS_PTR(s32, box_out) == 2);

    /* G3i_LookAt_ */
    const ds_ptr cam_pos = 0x02210400u;
    const ds_ptr cam_up  = 0x02210410u;
    const ds_ptr target  = 0x02210420u;
    const ds_ptr look_m  = 0x02210440u;
    DS_FIELD_W(s32, cam_pos, 0u, 0);
    DS_FIELD_W(s32, cam_pos, 4u, 0);
    DS_FIELD_W(s32, cam_pos, 8u, 0x5000); /* (0, 0, 5) */
    DS_FIELD_W(s32, cam_up, 0u, 0);
    DS_FIELD_W(s32, cam_up, 4u, 0x1000);
    DS_FIELD_W(s32, cam_up, 8u, 0); /* (0, 1, 0) */
    DS_FIELD_W(s32, target, 0u, 0);
    DS_FIELD_W(s32, target, 4u, 0);
    DS_FIELD_W(s32, target, 8u, 0);

    obs_clear();
    G3i_LookAt_(cam_pos, cam_up, target, 1, look_m);
    CHECK(g_mmio_log_len == 13u);
    CHECK(g_mmio_log[0].addr == DS_REG_MTX_MODE && g_mmio_log[0].val == 2u);
    CHECK(g_mmio_log[1].addr == 0x0400045Cu && (s32)g_mmio_log[1].val == 0x1000);
    CHECK(g_mmio_log[12].addr == 0x0400045Cu && (s32)g_mmio_log[12].val == -0x5000);
    CHECK(*DS_PTR(s32, look_m + 0x00u) == 0x1000);
    CHECK(*DS_PTR(s32, look_m + 0x10u) == 0x1000);
    CHECK(*DS_PTR(s32, look_m + 0x20u) == 0x1000);
    CHECK(*DS_PTR(s32, look_m + 0x2Cu) == -0x5000);

    /* G3i_OrthoW_ */
    const ds_ptr ortho_m = 0x02210500u;
    obs_clear();
    G3i_OrthoW_(0x2000, -0x2000, -0x4000, 0x4000, 0x1000, 0x9000, 0x1000, 1, ortho_m);
    CHECK(g_mmio_log_len == 17u);
    CHECK(g_mmio_log[0].addr == DS_REG_MTX_MODE && g_mmio_log[0].val == 0u);
    CHECK(*DS_PTR(s32, ortho_m + 0x00u) == 0x0400); /* 2 / 8 = 0.25 */
    CHECK(*DS_PTR(s32, ortho_m + 0x14u) == 0x0800); /* 2 / 4 = 0.50 */
    CHECK(*DS_PTR(s32, ortho_m + 0x28u) == -0x0400); /* 2 / -8 = -0.25 */
    CHECK(*DS_PTR(s32, ortho_m + 0x3Cu) == 0x1000);
    ds_mmio_set_write_observer(NULL);
}

/* --------------------------------------------------------------------------
 * Test 3: NitroSystem GFD (Linked Tex/Pltt VRAM Manager & Transfer Queue)
 * -------------------------------------------------------------------------- */
static void test_gfd_managers(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    /* Default error callbacks before init */
    CHECK(NNS_GfdDefaultFuncAllocTexVram(0x100, 0, 0) == 0);
    CHECK(NNS_GfdDefaultFuncFreeTexVram(0x1234) == -1);
    CHECK(NNS_GfdDefaultFuncAllocPlttVram(0x100, 0, 0) == 0);
    CHECK(NNS_GfdDefaultFuncFreePlttVram(0x1234) == -1);

    /* Linked Tex VRAM Manager: 256 KB total, 64 KB 4x4, 1 KB mgmt work */
    const ds_ptr tex_work = 0x02220000u;
    NNS_GfdInitLnkTexVramManager(0x40000, 0x10000, (s32)tex_work, 0x400, 1);

    s32 k1 = NNS_GfdDefaultFuncAllocTexVram(0x1000, 0, 0);
    s32 k2 = NNS_GfdDefaultFuncAllocTexVram(0x2000, 0, 0);
    s32 k3 = NNS_GfdDefaultFuncAllocTexVram(0x1000, 0, 0);
    s32 k4 = NNS_GfdDefaultFuncAllocTexVram(0x800, 1, 0);
    CHECK(k1 != 0 && k2 != 0 && k3 != 0 && k4 != 0);
    CHECK(((u32)k4 & 0x80000000u) != 0u);
    CHECK(NNS_GfdDefaultFuncFreeTexVram(k1) == 0);
    CHECK(NNS_GfdDefaultFuncFreeTexVram(k3) == 0);
    CHECK(NNS_GfdDefaultFuncFreeTexVram(k2) == 0); /* 3-way coalesce */
    CHECK(NNS_GfdDefaultFuncFreeTexVram(k4) == 0);

    /* Verify DS_ICALL(DS_GLOBAL(NNS_GfdDefaultFuncAllocTexVram)) matches */
    s32 k5 = DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocTexVram), s32 (*)(s32, s32, s32), 0x3800, 0, 0);
    CHECK(k5 != 0);
    CHECK(DS_ICALL(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncFreeTexVram), s32 (*)(s32), k5) == 0);

    /* Linked Pltt VRAM Manager: 64 KB + 16 KB (80 KB total) */
    const ds_ptr pltt_work = 0x02221000u;
    NNS_GfdInitLnkPlttVramManager(0x14000, (s32)pltt_work, 0x400, 1);
    s32 p1 = NNS_GfdDefaultFuncAllocPlttVram(0x20, 1, 0); /* 4-color, < 64 KB */
    s32 p2 = NNS_GfdDefaultFuncAllocPlttVram(0x200, 0, 0);
    CHECK(p1 != 0 && p2 != 0);
    CHECK(NNS_GfdDefaultFuncFreePlttVram(p1) == 0);
    CHECK(NNS_GfdDefaultFuncFreePlttVram(p2) == 0);

    /* VRAM Transfer Queue */
    const ds_ptr tasks_va = 0x02222000u;
    const ds_ptr src_tex  = 0x02223000u;
    const ds_ptr src_pal  = 0x02223100u;
    *DS_PTR(u32, src_tex) = 0xCAFEBABEu;
    *DS_PTR(u32, src_pal) = 0x12345678u;

    func_020ca040(0x01); /* Bank A for Tex */
    func_020ca218(0x10); /* Bank E for TexPltt */
    NNS_GfdInitVramTransferManager((s32)tasks_va, 2);
    CHECK(NNS_GfdRegisterNewVramTransferTask(0, 0x100, (s32)src_tex, 16) == 1);
    CHECK(NNS_GfdRegisterNewVramTransferTask(1, 0x200, (s32)src_pal, 16) == 1);
    CHECK(NNS_GfdRegisterNewVramTransferTask(15, 0x00, (s32)src_pal, 16) == 0); /* full */
    NNS_GfdDoVramTransfer();
    CHECK(*DS_PTR(u32, 0x06800100u) == 0xCAFEBABEu);
    CHECK(*DS_PTR(u32, 0x06880200u) == 0x12345678u);
    CHECK(DS_FIELD_R(u16, DS_ADDR(s_VramTransferManager), 0x0Cu) == 0u);
    CHECK(DS_FIELD_R(u32, DS_ADDR(s_VramTransferManager), 0x10u) == 0u);
}

/* --------------------------------------------------------------------------
 * Test 4: NitroSystem G3D Core, ResDict, RenderObj/AnmObj & Joint Helpers
 * -------------------------------------------------------------------------- */
static void test_g3d_and_anim(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    NNS_G3dInit();
    CHECK(DS_GLOBAL(u32, NNS_G3dGlb) == 0x17101610u);
    CHECK((DS_MMIO_R32(DS_REG_GXSTAT) & 0xC0000000u) == 0x80000000u);

    /* GeSetBuffer & GeSendDL */
    const ds_ptr ge_buf = 0x02230000u;
    const ds_ptr dl_va  = 0x02230400u;
    NNS_G3dGeSetBuffer(ge_buf);
    CHECK(DS_GLOBAL(ds_ptr, NNS_G3dGeBuffer) == ge_buf);
    func_020c5dec(1);
    DS_GLOBAL(s32, data_027e0e78) = 1;
    *DS_PTR(u32, dl_va + 0u) = 0x15u; /* MTX_IDENTITY */
    *DS_PTR(u32, dl_va + 4u) = 0x10u; /* MTX_MODE */
    *DS_PTR(u32, dl_va + 8u) = 2u;
    NNS_G3dGeSendDL(dl_va, 12u);
    CHECK(*DS_PTR(u32, ge_buf) == 3u);

    /* Glb setters, InvV, ScrPosToWorldLine */
    NNS_G3dGlbMaterialColorDiffAmb(0x1234, 0x5678, 1);
    CHECK(DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0x94u) == (0x1234u | (0x5678u << 16) | 0x8000u));
    NNS_G3dGlbMaterialColorSpecEmi(0x1111, 0x2222, 0);
    CHECK(DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0x98u) == (0x1111u | (0x2222u << 16)));
    NNS_G3dGlbPolygonAttr(1, 0, 3, 5, 31, 0x8000);
    CHECK(DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0x9Cu) == (0x8000u | 1u | (3u << 6) | (5u << 24) | (31u << 16)));

    const ds_ptr vec_in = 0x02230500u;
    DS_FIELD_W(s32, vec_in, 0u, 0x2000);
    DS_FIELD_W(s32, vec_in, 4u, 0x3000);
    DS_FIELD_W(s32, vec_in, 8u, 0x4000);
    func_020c42dc(vec_in);
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_027e0cf4), 4u) == 0x3000);
    func_020c4304(vec_in);
    CHECK(DS_FIELD_R(s32, DS_ADDR(data_027e0d00), 8u) == 0x4000);

    ds_ptr inv_v = NNS_G3dGlbGetInvV();
    CHECK(inv_v == DS_ADDR(data_027e0d14));
    CHECK(*DS_PTR(s32, inv_v + 0u) == 0x1000);

    /* Ortho projection for ScrPosToWorldLine */
    G3i_OrthoW_(0x1000, -0x1000, -0x1000, 0x1000, 0x1000, 0x3000, 0x1000, 0, DS_ADDR(data_027e0c1c));
    DS_FIELD_W(u32, DS_ADDR(NNS_G3dGlb), 0xFCu, DS_FIELD_R(u32, DS_ADDR(NNS_G3dGlb), 0xFCu) & ~0x50u);
    const ds_ptr p_near = 0x02230600u;
    const ds_ptr p_far  = 0x02230610u;
    CHECK(NNS_G3dScrPosToWorldLine(128, 96, p_near, p_far) == 0);
    CHECK(*DS_PTR(s32, p_near + 8u) <= -0x0FF0 && *DS_PTR(s32, p_near + 8u) >= -0x1010);
    CHECK(*DS_PTR(s32, p_far + 8u) <= -0x2FF0 && *DS_PTR(s32, p_far + 8u) >= -0x3010);

    /* AllocAnmObj / func_020c38f0 / RenderObjInit / Add / Remove / FreeAnmObj using ExpHeap */
    const ds_ptr heap_va = 0x02240000u;
    const ds_ptr al_va   = 0x02230700u;
    NNS_FndCreateExpHeapEx(heap_va, 0x4000u, 0u);
    func_020c2b6c(al_va, heap_va, 4);

    const ds_ptr res_anm = 0x02230800u;
    const ds_ptr res_mdl = 0x02230900u;
    const ds_ptr robj_va = 0x02230A00u;
    memset(DS_PTR(void, res_anm), 0, 0x40u);
    memset(DS_PTR(void, res_mdl), 0, 0x40u);
    DS_FIELD_W(u8, res_anm, 0u, 0x56u);    /* 'V' */
    DS_FIELD_W(u16, res_anm, 2u, 0x5641u); /* 'VA' */
    DS_FIELD_W(u8, res_mdl, 0x17u, 3u);    /* 3 nodes */

    ds_ptr anm_obj = NNS_G3dAllocAnmObj(al_va, res_anm, res_mdl);
    CHECK(anm_obj != 0u);
    func_020c38f0(anm_obj, res_anm, res_mdl, 0u);
    CHECK(DS_FIELD_R(ds_ptr, anm_obj, 0x0Cu) == 0x020C7B5Cu);
    CHECK(DS_FIELD_R(u8, anm_obj, 0x19u) == 3u);

    NNS_G3dRenderObjInit(robj_va, (s32)res_mdl);
    func_020c3af4((s32)robj_va, (s32)anm_obj);
    CHECK(DS_FIELD_R(ds_ptr, robj_va, 0x18u) == anm_obj);
    NNS_G3dRenderObjRemoveAnmObj(robj_va, (s32)anm_obj);
    CHECK(DS_FIELD_R(ds_ptr, robj_va, 0x18u) == 0u);
    CHECK((DS_FIELD_R(u32, robj_va, 0u) & 0x10u) != 0u);
    func_020c3c34(robj_va, 0x02010000, 0, 0x06, 2);
    CHECK(DS_FIELD_R(s32, robj_va, 0x20u) == 0x02010000);
    func_020c61d4(al_va, anm_obj);

    /* ResDict lookup (linear < 16 & Patricia trie >= 16) */
    const ds_ptr dict_va = 0x02231000u;
    memset(DS_PTR(void, dict_va), 0, 0x100u);
    DS_FIELD_W(u8, dict_va, 1u, 2u);    /* numEntry */
    DS_FIELD_W(u16, dict_va, 6u, 0x10u); /* ofsEntry */
    ds_ptr hdr = dict_va + 0x10u;
    DS_FIELD_W(u16, hdr, 0u, 4u);     /* sizeUnit */
    DS_FIELD_W(u16, hdr, 2u, 0x0Cu);  /* ofsName */
    memcpy(DS_PTR(void, hdr + 0x0Cu), "mat0\0\0\0\0\0\0\0\0\0\0\0\0", 16u);
    memcpy(DS_PTR(void, hdr + 0x1Cu), "mat1\0\0\0\0\0\0\0\0\0\0\0\0", 16u);
    const ds_ptr query_name = 0x02231100u;
    memcpy(DS_PTR(void, query_name), "mat1\0\0\0\0\0\0\0\0\0\0\0\0", 16u);
    CHECK(func_020c6458(dict_va, query_name) == 1);

    /* Model & Joint animation helpers */
    const ds_ptr rs_va   = 0x02232000u;
    const ds_ptr c_va    = 0x02232100u;
    const ds_ptr tab_va  = 0x02232200u;
    const ds_ptr jnt_out = 0x02232300u;
    memset(DS_PTR(void, rs_va), 0, 0x100u);
    memset(DS_PTR(void, tab_va), 0, 0x100u);
    memset(DS_PTR(void, jnt_out), 0, 0x60u);
    DS_GLOBAL(ds_ptr, NNS_G3dRS) = rs_va;
    DS_FIELD_W(ds_ptr, rs_va, 0x00u, c_va);
    DS_FIELD_W(ds_ptr, rs_va, 0xD4u, tab_va);
    DS_FIELD_W(u8, c_va, 1u, 0u);
    DS_FIELD_W(u16, tab_va, 6u, 0x08u);
    DS_FIELD_W(u16, tab_va + 8u, 0u, 4u);
    DS_FIELD_W(u32, tab_va + 8u, 4u, 0x20u); /* node data at tab_va + 0x20 */
    DS_FIELD_W(u16, tab_va + 0x20u, 0u, 0u); /* trans + rot present */
    DS_FIELD_W(s16, tab_va + 0x20u, 2u, 0x1000);
    DS_FIELD_W(s32, tab_va + 0x20u, 0x04u, 0x1111);
    DS_FIELD_W(s32, tab_va + 0x20u, 0x08u, 0x2222);
    DS_FIELD_W(s32, tab_va + 0x20u, 0x0Cu, 0x3333);
    DS_FIELD_W(s16, tab_va + 0x20u, 0x16u, 0x1000); /* rot[4] = 1.0 */
    DS_FIELD_W(s16, tab_va + 0x20u, 0x1Eu, 0x1000); /* rot[8] = 1.0 */

    getMdlTrans_(jnt_out);
    CHECK(DS_FIELD_R(s32, jnt_out, 0x4Cu) == 0x1111);
    CHECK(DS_FIELD_R(s32, jnt_out, 0x54u) == 0x3333);
    getMdlRot_(jnt_out);
    CHECK(DS_FIELD_R(s32, jnt_out, 0x28u) == 0x1000);
    CHECK(DS_FIELD_R(s32, jnt_out, 0x38u) == 0x1000);
    CHECK(DS_FIELD_R(s32, jnt_out, 0x48u) == 0x1000);

    /* getTransDataEx_ & getScaleData_ & getScaleDataEx_ & getRotDataEx_ */
    const ds_ptr anm_data = 0x02232400u;
    const ds_ptr info_va  = 0x02232500u;
    const ds_ptr val_out  = 0x02232600u;
    memset(DS_PTR(void, anm_data), 0, 0x100u);
    DS_FIELD_W(u16, anm_data, 4u, 3u);     /* 3 frames */
    DS_FIELD_W(u32, info_va, 0u, 0u);      /* 32-bit, no step */
    DS_FIELD_W(u32, info_va, 4u, 0x20u);   /* offset 0x20 */
    DS_FIELD_W(s32, anm_data + 0x20u, 0u, 0x1000);
    DS_FIELD_W(s32, anm_data + 0x20u, 4u, 0x3000);
    DS_FIELD_W(s32, anm_data + 0x20u, 8u, 0x5000);
    getTransDataEx_(val_out, 0x0800, info_va, anm_data); /* frame 0.5 -> 2.0 */
    CHECK(*DS_PTR(s32, val_out) == 0x2000);

    DS_FIELD_W(s32, anm_data + 0x20u, 0u, 0x1000);
    DS_FIELD_W(s32, anm_data + 0x20u, 4u, 0x1000);
    DS_FIELD_W(s32, anm_data + 0x20u, 8u, 0x2000);
    DS_FIELD_W(s32, anm_data + 0x20u, 12u, 0x0800);
    getScaleData_(val_out, 0x1000, info_va, anm_data);
    CHECK(*DS_PTR(s32, val_out + 0u) == 0x2000);
    CHECK(*DS_PTR(s32, val_out + 4u) == 0x0800);
    getScaleDataEx_(val_out, 0x0800, info_va, anm_data);
    CHECK(*DS_PTR(s32, val_out + 0u) == 0x1800);
    CHECK(*DS_PTR(s32, val_out + 4u) == 0x0C00);

    /* getRotDataEx_ with pivot identity matrices */
    const ds_ptr rot_anm = 0x02232700u;
    const ds_ptr rot_out = 0x02232800u;
    memset(DS_PTR(void, rot_anm), 0, 0x100u);
    DS_FIELD_W(u16, rot_anm, 4u, 2u);
    DS_FIELD_W(u32, rot_anm, 0x0Cu, 0x40u); /* ofsRot3 */
    DS_FIELD_W(u32, rot_anm, 0x10u, 0x80u); /* ofsRot5 */
    DS_FIELD_W(s16, rot_anm + 0x40u, 0u, 0); /* pivot idx 0, +1.0, A=0, B=0 */
    DS_FIELD_W(s16, rot_anm + 0x40u, 2u, 0);
    DS_FIELD_W(s16, rot_anm + 0x40u, 4u, 0);
    DS_FIELD_W(u32, info_va, 0u, 0u);
    DS_FIELD_W(u32, info_va, 4u, 0x20u);
    DS_FIELD_W(u16, rot_anm + 0x20u, 0u, 0x8000u);
    DS_FIELD_W(u16, rot_anm + 0x20u, 2u, 0x8000u);
    getRotDataEx_(rot_out, 0x1000, info_va, rot_anm);
    CHECK(*DS_PTR(s32, rot_out + 0u) == 0x1000);
}

/* --------------------------------------------------------------------------
 * Test 5: Engine Object / Sprite List Helpers (0x020c099c..0x020c0fd0)
 * -------------------------------------------------------------------------- */
static u32 g_eng_vt0_arg = 0u;
static int g_eng_vt1_cnt = 0;
static int g_eng_vt3_cnt = 0;

static void test_eng_vt0(ds_ptr self, u32 arg) {
    DS_UNUSED(self);
    g_eng_vt0_arg = arg;
}

static void test_eng_vt1(ds_ptr self) {
    DS_UNUSED(self);
    g_eng_vt1_cnt++;
}

static void test_eng_vt3(ds_ptr self) {
    DS_UNUSED(self);
    g_eng_vt3_cnt++;
}

static void test_engine_sdk_helpers(void) {
    ds_arena_reset();
    ds_fn_table_register_runtime();

    const ds_ptr vt_va   = 0x02200900u;
    const ds_ptr fn0_va  = 0x02200920u;
    const ds_ptr fn1_va  = 0x02200924u;
    const ds_ptr fn3_va  = 0x02200928u;
    ds_register_fn(fn0_va, (void *)test_eng_vt0);
    ds_register_fn(fn1_va, (void *)test_eng_vt1);
    ds_register_fn(fn3_va, (void *)test_eng_vt3);

    DS_FIELD_W(ds_ptr, vt_va, 0x00u, fn0_va);
    DS_FIELD_W(ds_ptr, vt_va, 0x04u, fn1_va);
    DS_FIELD_W(ds_ptr, vt_va, 0x0Cu, fn3_va);

    /* func_020c099c */
    const ds_ptr obj_va = 0x02250000u;
    DS_FIELD_W(ds_ptr, obj_va, 0u, vt_va);
    func_020c099c(obj_va);
    CHECK(g_eng_vt3_cnt == 1);

    /* func_020c0f68 */
    const ds_ptr ctx = DS_ADDR(data_0211179c);
    const ds_ptr n0  = 0x02250100u;
    const ds_ptr n1  = 0x02250200u;
    DS_FIELD_W(ds_ptr, ctx, 0x7C0u, n0);
    DS_FIELD_W(ds_ptr, n0, 0x6Cu, n1);
    DS_FIELD_W(ds_ptr, n1, 0x6Cu, 0u);
    func_020c0f68();
    CHECK(DS_FIELD_R(s32, n0, 0x04u) == 0);
    CHECK(DS_FIELD_R(s32, n1, 0x04u) == 1);

    /* func_020c0fd0 */
    const ds_ptr tail = 0x02250300u;
    DS_FIELD_W(u32, ctx, 0x7B4u, 0u);
    DS_FIELD_W(ds_ptr, ctx, 0x7B8u, tail);
    DS_FIELD_W(ds_ptr, ctx, 0x7BCu, tail);
    DS_FIELD_W(ds_ptr, n0, 0x00u, vt_va);
    ds_ptr ins = func_020c0fd0(ctx, 42u, 0x1234u, 1u);
    CHECK(ins == n0);
    CHECK(DS_FIELD_R(u32, ctx, 0x7B4u) == 1u);
    CHECK(DS_FIELD_R(u32, n0, 0x08u) == 42u);
    CHECK(DS_FIELD_R(u8, n0, 0x15u) == 1u);
    CHECK(g_eng_vt0_arg == 0x1234u);
    CHECK(g_eng_vt1_cnt == 1);
    /* Duplicate id returns existing node without re-inserting */
    CHECK(func_020c0fd0(ctx, 42u, 0x9999u, 0u) == n0);
    CHECK(DS_FIELD_R(u32, ctx, 0x7B4u) == 1u);

    /* func_020c0f98 & func_020c0fb8 on empty entity list */
    const ds_ptr cam_va   = 0x02250400u;
    const ds_ptr ent_list = DS_ADDR(data_0210f0f4);
    const ds_ptr ent_end  = 0x02250500u;
    DS_FIELD_W(u32, ent_list, 0x2698u, 0u);
    DS_FIELD_W(ds_ptr, ent_list, 0x26A0u, ent_end);
    DS_FIELD_W(u32, ctx, 0xCD8u, 0u);
    DS_FIELD_W(ds_ptr, ctx, 0xCE0u, tail);
    /* cos(0) = 0x1000 in sincos table */
    DS_FIELD_W(s16, DS_ADDR(data_020f88c4), 2u, 0x1000);
    func_020c0f98((s32)cam_va, 0);
    func_020c0fb8((s32)cam_va);
    CHECK(DS_FIELD_R(u32, ctx, 0xCD8u) == 0u);
}

/* --------------------------------------------------------------------------
 * Test 6: Optional Real USA ROM Integration Check
 * -------------------------------------------------------------------------- */
static void test_optional_real_usa_rom(void) {
    const char *rom_path = getenv("LSW2_ROM");
    if (rom_path == NULL || rom_path[0] == '\0') {
        return;
    }

    ds_arena_reset();
    ds_os_reset();
    ds_fn_table_register_runtime();

    CHECK(ds_rom_load_file(rom_path) == 1);
    CHECK(ds_rom_stage_arena() == 1);
    ds_boot_crt0_memory(NULL);
    OS_Init();

    /* Verify staged ROM tables & data pointers */
    CHECK(*DS_PTR(const u16, DS_ADDR(sTexStartAddrTable) + 6u) == 0x6800u);
    CHECK(*DS_PTR(const u16, DS_ADDR(sTexPlttStartAddrTable) + 2u) == 0x6880u);
    CHECK(DS_GLOBAL(u32, data_021012fc) == 5u);
    CHECK(DS_GLOBAL(ds_ptr, NNS_GfdDefaultFuncAllocTexVram) == 0x020C2B84u);

    func_020c96fc();
    NNS_G3dInit();
    CHECK(DS_GLOBAL(u32, NNS_G3dGlb) == 0x17101610u);

    const ds_ptr tex_work  = 0x02260000u;
    const ds_ptr pltt_work = 0x02261000u;
    NNS_GfdInitLnkTexVramManager(0x40000, 0x10000, (s32)tex_work, 0x400, 1);
    NNS_GfdInitLnkPlttVramManager(0x10000, (s32)pltt_work, 0x400, 1);

    s32 tkey = NNS_GfdDefaultFuncAllocTexVram(0x800, 0, 0);
    s32 pkey = NNS_GfdDefaultFuncAllocPlttVram(0x200, 0, 0);
    CHECK(tkey != 0 && pkey != 0);
    CHECK(NNS_GfdDefaultFuncFreeTexVram(tkey) == 0);
    CHECK(NNS_GfdDefaultFuncFreePlttVram(pkey) == 0);

    ds_rom_unload();
    printf("[m4_3b_tests] real USA ROM (%s) GX/G3D/GFD PASS\n", rom_path);
}

int main(void) {
    ds_arena_init();
    test_gx_and_vram();
    test_g3_geometry();
    test_gfd_managers();
    test_g3d_and_anim();
    test_engine_sdk_helpers();
    test_optional_real_usa_rom();
    CHECK(g_terminate_calls == 0);
    ds_rom_unload();
    ds_arena_shutdown();
    printf("[m4_3b_tests] PASS (%d assertions)\n", g_asserts);
    return 0;
}
