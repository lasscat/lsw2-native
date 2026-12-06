/*
 * lsw2-native: Pure C11 NitroSDK Graphics (GX / GXS / G3 / G3X / G3i / GXx) HLE.
 *
 * Verified against USA ARM9 objects (0x020c96fc..0x020cc7fc) and ../lsw2-cpp/src/auto/.
 */
#include "ds_compat.h"
#include "game_protos.h"
#include "ds_gx.h"

/* --------------------------------------------------------------------------
 * Hardware Register & State Offsets
 * -------------------------------------------------------------------------- */

enum {
    DS_REG_BG0CNT        = 0x04000008u,
    DS_REG_BG1CNT        = 0x0400000Au,
    DS_REG_BG2PA         = 0x04000020u,
    DS_REG_BG2PD         = 0x04000026u,
    DS_REG_BG3PA         = 0x04000030u,
    DS_REG_BG3PD         = 0x04000036u,
    DS_REG_DISP3DCNT     = 0x04000060u,
    DS_REG_MASTER_BRIGHT = 0x0400006Cu,
    DS_REG_DMA0SAD_REG   = 0x040000B0u,
    DS_REG_DMA0_FILL_REG = 0x040000E0u,
    DS_REG_VRAMCNT_A_REG = 0x04000240u,
    DS_REG_VRAMCNT_B_REG = 0x04000241u,
    DS_REG_VRAMCNT_C_REG = 0x04000242u,
    DS_REG_VRAMCNT_D_REG = 0x04000243u,
    DS_REG_VRAMCNT_E_REG = 0x04000244u,
    DS_REG_VRAMCNT_F_REG = 0x04000245u,
    DS_REG_VRAMCNT_G_REG = 0x04000246u,
    DS_REG_VRAMCNT_H_REG = 0x04000248u,
    DS_REG_VRAMCNT_I_REG = 0x04000249u,
    DS_REG_ALPHTEST_REF  = 0x04000330u,
    DS_REG_CLEAR_COLOR   = 0x04000350u,
    DS_REG_CLEAR_DEPTH   = 0x04000354u,
    DS_REG_FOG_OFFSET    = 0x0400035Cu,
    DS_REG_FOG_TABLE     = 0x04000360u,
    DS_REG_MTX_LOAD_4X4  = 0x04000458u,
    DS_REG_MTX_LOAD_4X3  = 0x0400045Cu,
    DS_REG_ALPHA_TEST    = 0x040004A4u,
    DS_REG_TOON_TABLE    = 0x040004D0u,
    DS_REG_SWAP_BUFFERS  = 0x04000540u,
    DS_REG_RDLINES_COUNT = 0x04000504u,
    DS_REG_CLIPMTX_RES   = 0x04000640u,
    DS_REG_VECMTX_RES    = 0x04000680u,
    DS_REG_BG0CNT_SUB    = 0x04001008u,
    DS_REG_BG1CNT_SUB    = 0x0400100Au,
    DS_REG_BG2PA_SUB     = 0x04001020u,
    DS_REG_BG2PD_SUB     = 0x04001026u,
    DS_REG_BG3PA_SUB     = 0x04001030u,
    DS_REG_BG3PD_SUB     = 0x04001036u
};

/* gGXState (0x02115368) 16-bit field offsets */
enum {
    GXSTATE_LCDC          = 0x00u,
    GXSTATE_BG            = 0x02u,
    GXSTATE_OBJ           = 0x04u,
    GXSTATE_ARM7          = 0x06u,
    GXSTATE_TEX           = 0x08u,
    GXSTATE_TEX_PLTT      = 0x0Au,
    GXSTATE_CLEAR_IMAGE   = 0x0Cu,
    GXSTATE_BG_EXT_PLTT   = 0x0Eu,
    GXSTATE_OBJ_EXT_PLTT  = 0x10u,
    GXSTATE_SUB_BG        = 0x12u,
    GXSTATE_SUB_OBJ       = 0x14u,
    GXSTATE_SUB_BG_EXT    = 0x16u,
    GXSTATE_SUB_OBJ_EXT   = 0x18u
};

/* sSubBGExtPltt (0x02115384) 32-bit field offsets */
enum {
    EXTPLTT_SUB_BG        = 0x00u,
    EXTPLTT_OBJ_ADDR      = 0x04u,
    EXTPLTT_OBJ_BANK      = 0x08u,
    EXTPLTT_BG_OFFSET     = 0x0Cu,
    EXTPLTT_BG_ADDR       = 0x10u,
    EXTPLTT_BG_BANK       = 0x14u,
    EXTPLTT_SUB_OBJ       = 0x18u
};

/* sClrImg (0x021153A0) 32-bit field offsets */
enum {
    CLRIMG_BANK           = 0x00u,
    CLRIMG_TEX_ADDR       = 0x04u,
    CLRIMG_TEX_PLTT_ADDR  = 0x08u,
    CLRIMG_TEX_PLTT_BANK  = 0x0Cu,
    CLRIMG_ADDR           = 0x10u,
    CLRIMG_TEX_BANK       = 0x14u,
    CLRIMG_TEX_ADDR2      = 0x18u,
    CLRIMG_TEX_SIZE1      = 0x1Cu
};

static const u16 k_tex_start_addr_table[16][3] = {
    { 0x0000u, 0x0000u, 0x0000u },
    { 0x6800u, 0x0000u, 0x0000u },
    { 0x6820u, 0x0000u, 0x0000u },
    { 0x6800u, 0x0000u, 0x0000u },
    { 0x6840u, 0x0000u, 0x0000u },
    { 0x6800u, 0x6840u, 0x0020u },
    { 0x6820u, 0x0000u, 0x0000u },
    { 0x6800u, 0x0000u, 0x0000u },
    { 0x6860u, 0x0000u, 0x0000u },
    { 0x6800u, 0x6860u, 0x0020u },
    { 0x6820u, 0x6860u, 0x0020u },
    { 0x6800u, 0x6860u, 0x0040u },
    { 0x6840u, 0x0000u, 0x0000u },
    { 0x6800u, 0x6840u, 0x0020u },
    { 0x6820u, 0x0000u, 0x0000u },
    { 0x6800u, 0x0000u, 0x0000u }
};

static const u16 k_tex_pltt_start_addr_table[8] = {
    0x0000u, 0x6880u, 0x6890u, 0x6880u, 0x6894u, 0x0000u, 0x6890u, 0x6880u
};

/* --------------------------------------------------------------------------
 * Internal Helpers
 * -------------------------------------------------------------------------- */

static void gx_dma_fill32(s32 dma_no, ds_ptr dst, u32 data, u32 size) {
    if (size == 0u) {
        return;
    }
    if (dma_no != -1) {
        u32 ch       = (u32)dma_no & 3u;
        u32 fill_reg = DS_REG_DMA0_FILL_REG + ch * 4u;
        u32 dma_base = DS_REG_DMA0SAD_REG + ch * 12u;
        DS_MMIO_W32(fill_reg, data);
        MIi_CpuClear32(data, dst, size);
        DS_MMIO_W32(dma_base + 0u, fill_reg);
        DS_MMIO_W32(dma_base + 4u, dst);
        DS_MMIO_W32(dma_base + 8u, 0x05000000u | (size >> 2));
    } else {
        MIi_CpuClear32(data, dst, size);
    }
}

static void gx_dma_or_cpu_copy32(ds_ptr src, ds_ptr dst, u32 size) {
    if (size == 0u) {
        return;
    }
    s32 dma_no = DS_GLOBAL(s32, GXi_DmaId);
    if (dma_no != -1) {
        MI_DmaCopy32(dma_no, (s32)src, (s32)dst, size);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

static void gx_dma_or_cpu_copy16_thresh(ds_ptr src, ds_ptr dst, u32 size) {
    if (size == 0u) {
        return;
    }
    s32 dma_no = DS_GLOBAL(s32, GXi_DmaId);
    if (dma_no != -1 && size > 0x1Cu) {
        MI_DmaCopy16(dma_no, (s32)src, (s32)dst, size);
    } else {
        for (u32 off = 0u; off + 2u <= size; off += 2u) {
            *DS_PTR(u16, dst + off) = *DS_PTR(const u16, src + off);
        }
    }
}

static void gx_dma_or_cpu_copy32_thresh(ds_ptr src, ds_ptr dst, u32 size) {
    if (size == 0u) {
        return;
    }
    s32 dma_no = DS_GLOBAL(s32, GXi_DmaId);
    if (dma_no != -1 && size > 0x30u) {
        MI_DmaCopy32(dma_no, (s32)src, (s32)dst, size);
    } else {
        MIi_CpuCopy32(src, dst, size);
    }
}

static void gx_vramcnt_set_lcdc(u32 lcdc) {
    static const u32 k_vramcnt_addrs[9] = {
        DS_REG_VRAMCNT_A_REG, DS_REG_VRAMCNT_B_REG, DS_REG_VRAMCNT_C_REG,
        DS_REG_VRAMCNT_D_REG, DS_REG_VRAMCNT_E_REG, DS_REG_VRAMCNT_F_REG,
        DS_REG_VRAMCNT_G_REG, DS_REG_VRAMCNT_H_REG, DS_REG_VRAMCNT_I_REG
    };
    for (u32 i = 0u; i < 9u; i++) {
        if ((lcdc & (1u << i)) != 0u) {
            DS_MMIO_W8(k_vramcnt_addrs[i], 0x80u);
        }
    }
}

static void gx_init_state(void) {
    ds_ptr state = DS_ADDR(gGXState);
    for (u32 off = 0u; off <= GXSTATE_SUB_OBJ_EXT; off += 2u) {
        DS_FIELD_W(u16, state, off, 0u);
    }
    DS_MMIO_W32(DS_REG_VRAMCNT_A_REG, 0u);
    DS_MMIO_W8(DS_REG_VRAMCNT_E_REG, 0u);
    DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0u);
    DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0u);
    DS_MMIO_W16(DS_REG_VRAMCNT_H_REG, 0u);
}

static u16 gx_reset_bank_for_x(ds_ptr field_va) {
    u16 prev = *DS_PTR(u16, field_va);
    *DS_PTR(u16, field_va) = 0u;
    ds_ptr lcdc_va = DS_ADDR(gGXState) + GXSTATE_LCDC;
    *DS_PTR(u16, lcdc_va) = (u16)(*DS_PTR(u16, lcdc_va) | prev);
    gx_vramcnt_set_lcdc((u32)prev);
    return prev;
}

static u16 gx_disable_bank_for_x(ds_ptr field_va) {
    static const u32 k_vramcnt_addrs[9] = {
        DS_REG_VRAMCNT_A_REG, DS_REG_VRAMCNT_B_REG, DS_REG_VRAMCNT_C_REG,
        DS_REG_VRAMCNT_D_REG, DS_REG_VRAMCNT_E_REG, DS_REG_VRAMCNT_F_REG,
        DS_REG_VRAMCNT_G_REG, DS_REG_VRAMCNT_H_REG, DS_REG_VRAMCNT_I_REG
    };
    u16 vram = *DS_PTR(u16, field_va);
    *DS_PTR(u16, field_va) = 0u;
    for (u32 i = 0u; i < 9u; i++) {
        if ((vram & (1u << i)) != 0u) {
            DS_MMIO_W8(k_vramcnt_addrs[i], 0u);
        }
    }
    return vram;
}

static u32 gx_get_size_of_x(u16 bank_mask) {
    static const u32 k_bank_sizes[9] = {
        0x20000u, 0x20000u, 0x20000u, 0x20000u,
        0x10000u, 0x04000u, 0x04000u, 0x08000u, 0x04000u
    };
    u32 total = 0u;
    for (u32 i = 0u; i < 9u; i++) {
        if ((bank_mask & (1u << i)) != 0u) {
            total += k_bank_sizes[i];
        }
    }
    return total;
}

static void gx_set_bank_for_obj_ext_pltt(s32 obj_ext_pltt) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_OBJ_EXT_PLTT);
    lcdc        = (u16)(~(u32)obj_ext_pltt & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_OBJ_EXT_PLTT, (u16)obj_ext_pltt);

    switch (obj_ext_pltt) {
        case 0x20:
            DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) | 0x80000000u);
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x85u);
            break;
        case 0x40:
            DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) | 0x80000000u);
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x85u);
            break;
        case 0x00:
            DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) & ~0x80000000u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

static void gx_set_bank_for_sub_obj_ext_pltt(s32 sub_obj_ext_pltt) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_SUB_OBJ_EXT);
    lcdc        = (u16)(~(u32)sub_obj_ext_pltt & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_SUB_OBJ_EXT, (u16)sub_obj_ext_pltt);

    switch (sub_obj_ext_pltt) {
        case 0x100:
            DS_MMIO_W32(DS_REG_DISPCNT_SUB, DS_MMIO_R32(DS_REG_DISPCNT_SUB) | 0x80000000u);
            DS_MMIO_W8(DS_REG_VRAMCNT_I_REG, 0x83u);
            break;
        case 0x000:
            DS_MMIO_W32(DS_REG_DISPCNT_SUB, DS_MMIO_R32(DS_REG_DISPCNT_SUB) & ~0x80000000u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

static void gx_set_bank_for_clear_image(s32 clear_image) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_CLEAR_IMAGE);
    lcdc        = (u16)(~(u32)clear_image & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_CLEAR_IMAGE, (u16)clear_image);

    switch (clear_image) {
        case 0x03:
            DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x93u);
            /* fallthrough */
        case 0x02:
            DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x9Bu);
            DS_MMIO_W16(DS_REG_DISP3DCNT, DS_MMIO_R16(DS_REG_DISP3DCNT) | 0x4000u);
            break;
        case 0x0C:
            DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x93u);
            /* fallthrough */
        case 0x08:
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x9Bu);
            DS_MMIO_W16(DS_REG_DISP3DCNT, DS_MMIO_R16(DS_REG_DISP3DCNT) | 0x4000u);
            break;
        case 0x00:
            DS_MMIO_W16(DS_REG_DISP3DCNT, (u16)(DS_MMIO_R16(DS_REG_DISP3DCNT) & ~0x4000u));
            break;
        case 0x01:
            DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x9Bu);
            DS_MMIO_W16(DS_REG_DISP3DCNT, DS_MMIO_R16(DS_REG_DISP3DCNT) | 0x4000u);
            break;
        case 0x04:
            DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x9Bu);
            DS_MMIO_W16(DS_REG_DISP3DCNT, DS_MMIO_R16(DS_REG_DISP3DCNT) | 0x4000u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

static ds_ptr gx_get_bg0_char_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(DS_REG_BG0CNT) & 0x1F00u) >> 8;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x38000000u) >> 27;
    return 0x06000000u + offset * 0x10000u + block_off * 0x800u;
}

static ds_ptr gx_get_bg1_char_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(DS_REG_BG1CNT) & 0x1F00u) >> 8;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x38000000u) >> 27;
    return 0x06000000u + offset * 0x10000u + block_off * 0x800u;
}

static ds_ptr gx_get_bg2_char_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(0x0400000Cu) & 0x1F00u) >> 8;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x38000000u) >> 27;
    return 0x06000000u + offset * 0x10000u + block_off * 0x800u;
}

static ds_ptr gx_get_bg3_char_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(0x0400000Eu) & 0x1F00u) >> 8;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x38000000u) >> 27;
    return 0x06000000u + offset * 0x10000u + block_off * 0x800u;
}

static ds_ptr gx_get_bg0_scr_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(DS_REG_BG0CNT) & 0x003Cu) >> 2;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x07000000u) >> 24;
    return 0x06000000u + offset * 0x10000u + block_off * 0x4000u;
}

static ds_ptr gx_get_bg1_scr_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(DS_REG_BG1CNT) & 0x003Cu) >> 2;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x07000000u) >> 24;
    return 0x06000000u + offset * 0x10000u + block_off * 0x4000u;
}

static ds_ptr gx_get_bg2_scr_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(0x0400000Cu) & 0x003Cu) >> 2;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x07000000u) >> 24;
    return 0x06000000u + offset * 0x10000u + block_off * 0x4000u;
}

static ds_ptr gx_get_bg3_scr_ptr(void) {
    u32 block_off = (u32)(DS_MMIO_R16(0x0400000Eu) & 0x003Cu) >> 2;
    u32 offset    = (DS_MMIO_R32(DS_REG_DISPCNT) & 0x07000000u) >> 24;
    return 0x06000000u + offset * 0x10000u + block_off * 0x4000u;
}

static ds_ptr gxs_get_bg_char_ptr(u32 idx) {
    u32 cnt_addr  = DS_REG_BG0CNT_SUB + idx * 2u;
    u32 block_off = (u32)(DS_MMIO_R16(cnt_addr) & 0x1F00u) >> 8;
    return 0x06200000u + (block_off << 11);
}

static ds_ptr gxs_get_bg_scr_ptr(u32 idx) {
    u32 cnt_addr  = DS_REG_BG0CNT_SUB + idx * 2u;
    u32 block_off = (u32)(DS_MMIO_R16(cnt_addr) & 0x003Cu) >> 2;
    return 0x06200000u + (block_off << 14);
}

/* --------------------------------------------------------------------------
 * Display, IRQ, Master Brightness & Default DMA
 * -------------------------------------------------------------------------- */

void func_020c96fc(void) {
    u16 pow = DS_MMIO_R16(DS_REG_POWCNT1);
    pow     = (u16)(pow | 0x8000u);
    DS_MMIO_W16(DS_REG_POWCNT1, pow);
    pow     = (u16)((pow & ~0x020Eu) | 0x020Eu);
    DS_MMIO_W16(DS_REG_POWCNT1, pow);
    DS_MMIO_W16(DS_REG_POWCNT1, (u16)(pow | 0x0001u));

    gx_init_state();

    while (DS_GLOBAL(u16, GXi_VRamLockId) == 0u) {
        s32 lock_id = func_020ccec8();
        if (lock_id == -3) {
            OS_Terminate();
        }
        DS_GLOBAL(u16, GXi_VRamLockId) = (u16)lock_id;
    }

    DS_MMIO_W16(DS_REG_DISPSTAT, 0u);
    DS_MMIO_W32(DS_REG_DISPCNT, 0u);

    s32 dma = DS_GLOBAL(s32, GXi_DmaId);
    gx_dma_fill32(dma, DS_REG_BG0CNT, 0u, 0x60u);
    DS_MMIO_W16(DS_REG_MASTER_BRIGHT, 0u);
    gx_dma_fill32(dma, DS_REG_DISPCNT_SUB, 0u, 0x70u);

    DS_MMIO_W16(DS_REG_BG2PA, 0x0100u);
    DS_MMIO_W16(DS_REG_BG2PD, 0x0100u);
    DS_MMIO_W16(DS_REG_BG3PA, 0x0100u);
    DS_MMIO_W16(DS_REG_BG3PD, 0x0100u);
    DS_MMIO_W16(DS_REG_BG2PA_SUB, 0x0100u);
    DS_MMIO_W16(DS_REG_BG2PD_SUB, 0x0100u);
    DS_MMIO_W16(DS_REG_BG3PA_SUB, 0x0100u);
    DS_MMIO_W16(DS_REG_BG3PD_SUB, 0x0100u);
}

s32 GX_HBlankIntr(s32 enabled) {
    u16 cur  = DS_MMIO_R16(DS_REG_DISPSTAT);
    s32 prev = (s32)(cur & 0x0010u);
    if (enabled != 0) {
        DS_MMIO_W16(DS_REG_DISPSTAT, (u16)(cur | 0x0010u));
    } else {
        DS_MMIO_W16(DS_REG_DISPSTAT, (u16)(cur & ~0x0010u));
    }
    return prev;
}

s32 func_020c987c(s32 enabled) {
    u16 cur  = DS_MMIO_R16(DS_REG_DISPSTAT);
    s32 prev = (s32)(cur & 0x0008u);
    if (enabled != 0) {
        DS_MMIO_W16(DS_REG_DISPSTAT, (u16)(cur | 0x0008u));
    } else {
        DS_MMIO_W16(DS_REG_DISPSTAT, (u16)(cur & ~0x0008u));
    }
    return prev;
}

void GX_DispOff(void) {
    u32 dispcnt                    = DS_MMIO_R32(DS_REG_DISPCNT);
    DS_GLOBAL(u16, sIsDispOn)      = 0u;
    DS_GLOBAL(u16, sDispMode)      = (u16)((dispcnt & 0x00030000u) >> 16);
    DS_MMIO_W32(DS_REG_DISPCNT, dispcnt & ~0x00030000u);
}

void func_020c98ec(void) {
    u32 dispcnt               = DS_MMIO_R32(DS_REG_DISPCNT);
    u16 disp_mode             = DS_GLOBAL(u16, sDispMode);
    DS_GLOBAL(u16, sIsDispOn) = 1u;
    if (disp_mode != 0u) {
        DS_MMIO_W32(DS_REG_DISPCNT, (dispcnt & ~0x00030000u) | ((u32)disp_mode << 16));
    } else {
        DS_MMIO_W32(DS_REG_DISPCNT, dispcnt | 0x00010000u);
    }
}

void GXx_SetMasterBrightness_(ds_ptr reg_va, s32 brightness) {
    u16 val;
    if (brightness == 0) {
        val = 0u;
    } else if (brightness > 0) {
        val = (u16)((u32)brightness | 0x4000u);
    } else {
        val = (u16)((u32)(0 - brightness) | 0x8000u);
    }
    if (reg_va >= 0x04000000u && reg_va < 0x04002000u) {
        DS_MMIO_W16(reg_va, val);
    } else {
        *DS_PTR(u16, reg_va) = val;
    }
}

s32 GX_SetDefaultDMA(s32 dma_no) {
    s32 prev = DS_GLOBAL(s32, GXi_DmaId);
    if (prev != -1) {
        while ((DS_MMIO_R32(DS_REG_DMA0SAD_REG + ((u32)prev & 3u) * 12u + 8u) & 0x80000000u) != 0u) {
        }
    }
    s32 irq                    = OS_DisableInterrupts();
    DS_GLOBAL(s32, GXi_DmaId)  = dma_no;
    OS_RestoreInterrupts(irq);
    return prev;
}

/* --------------------------------------------------------------------------
 * VRAM Bank Assignment & Queries
 * -------------------------------------------------------------------------- */

void GX_SetBankForBG(s32 bg) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_BG);
    lcdc        = (u16)(~(u32)bg & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_BG, (u16)bg);

    switch (bg) {
        case 0x08:
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x81u);
            break;
        case 0x0C:
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x89u);
            /* fallthrough */
        case 0x04:
            DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x81u);
            break;
        case 0x0E:
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x91u);
            /* fallthrough */
        case 0x06:
            DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x89u);
            /* fallthrough */
        case 0x02:
            DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x81u);
            break;
        case 0x0F:
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x99u);
            /* fallthrough */
        case 0x07:
            DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x91u);
            /* fallthrough */
        case 0x03:
            DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x89u);
            /* fallthrough */
        case 0x01:
            DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x81u);
            break;
        case 0x0B:
            DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x81u);
            DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x89u);
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x91u);
            break;
        case 0x0D:
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x91u);
            /* fallthrough */
        case 0x05:
            DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x81u);
            DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x89u);
            break;
        case 0x09:
            DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x81u);
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x89u);
            break;
        case 0x0A:
            DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x81u);
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x89u);
            break;
        case 0x70:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x99u);
            /* fallthrough */
        case 0x30:
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x91u);
            /* fallthrough */
        case 0x10:
            DS_MMIO_W8(DS_REG_VRAMCNT_E_REG, 0x81u);
            break;
        case 0x50:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x91u);
            DS_MMIO_W8(DS_REG_VRAMCNT_E_REG, 0x81u);
            break;
        case 0x60:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x89u);
            /* fallthrough */
        case 0x20:
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x81u);
            break;
        case 0x40:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x81u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void GX_SetBankForOBJ(s32 obj) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_OBJ);
    lcdc        = (u16)(~(u32)obj & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_OBJ, (u16)obj);

    switch (obj) {
        case 0x03:
            DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x8Au);
            /* fallthrough */
        case 0x01:
            DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x82u);
            break;
        case 0x02:
            DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x82u);
            break;
        case 0x70:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x9Au);
            /* fallthrough */
        case 0x30:
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x92u);
            /* fallthrough */
        case 0x10:
            DS_MMIO_W8(DS_REG_VRAMCNT_E_REG, 0x82u);
            break;
        case 0x50:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x92u);
            DS_MMIO_W8(DS_REG_VRAMCNT_E_REG, 0x82u);
            break;
        case 0x60:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x8Au);
            /* fallthrough */
        case 0x20:
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x82u);
            break;
        case 0x40:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x82u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void GX_SetBankForBGExtPltt(s32 bg_ext_pltt) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_BG_EXT_PLTT);
    lcdc        = (u16)(~(u32)bg_ext_pltt & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_BG_EXT_PLTT, (u16)bg_ext_pltt);

    switch (bg_ext_pltt) {
        case 0x10:
            DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) | 0x40000000u);
            DS_MMIO_W8(DS_REG_VRAMCNT_E_REG, 0x84u);
            break;
        case 0x40:
            DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) | 0x40000000u);
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x8Cu);
            break;
        case 0x60:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x8Cu);
            /* fallthrough */
        case 0x20:
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x84u);
            DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) | 0x40000000u);
            break;
        case 0x00:
            DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) & ~0x40000000u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void func_020ca040(s32 tex) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_TEX);
    lcdc        = (u16)(~(u32)tex & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_TEX, (u16)tex);

    if (tex == 0) {
        DS_MMIO_W16(DS_REG_DISP3DCNT, (u16)(DS_MMIO_R16(DS_REG_DISP3DCNT) & ~(1u | 0x1000u | 0x2000u)));
    } else {
        DS_MMIO_W16(DS_REG_DISP3DCNT, (u16)((DS_MMIO_R16(DS_REG_DISP3DCNT) & ~(0x1000u | 0x2000u)) | 1u));
        switch (tex) {
            case 0x05:
                DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x83u);
                DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x8Bu);
                break;
            case 0x09:
                DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x83u);
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x8Bu);
                break;
            case 0x0A:
                DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x83u);
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x8Bu);
                break;
            case 0x0B:
                DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x83u);
                DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x8Bu);
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x93u);
                break;
            case 0x0D:
                DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x83u);
                DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x8Bu);
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x93u);
                break;
            case 0x08:
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x83u);
                break;
            case 0x0C:
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x8Bu);
                /* fallthrough */
            case 0x04:
                DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x83u);
                break;
            case 0x0E:
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x93u);
                /* fallthrough */
            case 0x06:
                DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x8Bu);
                /* fallthrough */
            case 0x02:
                DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x83u);
                break;
            case 0x0F:
                DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x9Bu);
                /* fallthrough */
            case 0x07:
                DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x93u);
                /* fallthrough */
            case 0x03:
                DS_MMIO_W8(DS_REG_VRAMCNT_B_REG, 0x8Bu);
                /* fallthrough */
            case 0x01:
                DS_MMIO_W8(DS_REG_VRAMCNT_A_REG, 0x83u);
                break;
            default:
                break;
        }
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void func_020ca218(s32 tex_pltt) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_TEX_PLTT);
    lcdc        = (u16)(~(u32)tex_pltt & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_TEX_PLTT, (u16)tex_pltt);

    switch (tex_pltt) {
        case 0x60:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x8Bu);
            /* fallthrough */
        case 0x20:
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x83u);
            break;
        case 0x40:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x83u);
            break;
        case 0x70:
            DS_MMIO_W8(DS_REG_VRAMCNT_G_REG, 0x9Bu);
            /* fallthrough */
        case 0x30:
            DS_MMIO_W8(DS_REG_VRAMCNT_F_REG, 0x93u);
            /* fallthrough */
        case 0x10:
            DS_MMIO_W8(DS_REG_VRAMCNT_E_REG, 0x83u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void GX_SetBankForLCDC(s32 lcdc) {
    ds_ptr st = DS_ADDR(gGXState);
    DS_FIELD_W(u16, st, GXSTATE_LCDC, (u16)(DS_FIELD_R(u16, st, GXSTATE_LCDC) | (u16)lcdc));
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void GX_SetBankForSubBG(s32 sub_bg) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_SUB_BG);
    lcdc        = (u16)(~(u32)sub_bg & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_SUB_BG, (u16)sub_bg);

    switch (sub_bg) {
        case 0x004:
            DS_MMIO_W8(DS_REG_VRAMCNT_C_REG, 0x84u);
            break;
        case 0x180:
            DS_MMIO_W8(DS_REG_VRAMCNT_I_REG, 0x81u);
            /* fallthrough */
        case 0x080:
            DS_MMIO_W8(DS_REG_VRAMCNT_H_REG, 0x81u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void GX_SetBankForSubOBJ(s32 sub_obj) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_SUB_OBJ);
    lcdc        = (u16)(~(u32)sub_obj & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_SUB_OBJ, (u16)sub_obj);

    switch (sub_obj) {
        case 0x008:
            DS_MMIO_W8(DS_REG_VRAMCNT_D_REG, 0x84u);
            break;
        case 0x100:
            DS_MMIO_W8(DS_REG_VRAMCNT_I_REG, 0x82u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void GX_SetBankForSubBGExtPltt(s32 sub_bg_ext_pltt) {
    ds_ptr st   = DS_ADDR(gGXState);
    u16    lcdc = DS_FIELD_R(u16, st, GXSTATE_LCDC);
    u16    prev = DS_FIELD_R(u16, st, GXSTATE_SUB_BG_EXT);
    lcdc        = (u16)(~(u32)sub_bg_ext_pltt & (u32)(lcdc | prev));
    DS_FIELD_W(u16, st, GXSTATE_LCDC, lcdc);
    DS_FIELD_W(u16, st, GXSTATE_SUB_BG_EXT, (u16)sub_bg_ext_pltt);

    switch (sub_bg_ext_pltt) {
        case 0x080:
            DS_MMIO_W32(DS_REG_DISPCNT_SUB, DS_MMIO_R32(DS_REG_DISPCNT_SUB) | 0x40000000u);
            DS_MMIO_W8(DS_REG_VRAMCNT_H_REG, 0x82u);
            break;
        case 0x000:
            DS_MMIO_W32(DS_REG_DISPCNT_SUB, DS_MMIO_R32(DS_REG_DISPCNT_SUB) & ~0x40000000u);
            break;
        default:
            break;
    }
    gx_vramcnt_set_lcdc((u32)lcdc);
}

void func_020ca724(void) {
    (void)gx_reset_bank_for_x(DS_ADDR(data_0211537a));
}

void func_020ca738(void) {
    (void)gx_reset_bank_for_x(DS_ADDR(data_0211537c));
}

void func_020ca87c(void) {
    (void)gx_disable_bank_for_x(DS_ADDR(gGXState));
}

u16 GX_GetBankForBG(void) {
    return DS_FIELD_R(u16, DS_ADDR(gGXState), GXSTATE_BG);
}

u16 GX_GetBankForSubBG(void) {
    return DS_FIELD_R(u16, DS_ADDR(gGXState), GXSTATE_SUB_BG);
}

u32 GX_GetSizeOfTex(void) {
    return gx_get_size_of_x(DS_FIELD_R(u16, DS_ADDR(gGXState), GXSTATE_TEX));
}

u32 GX_GetSizeOfTexPltt(void) {
    return gx_get_size_of_x(DS_FIELD_R(u16, DS_ADDR(gGXState), GXSTATE_TEX_PLTT));
}

/* --------------------------------------------------------------------------
 * VRAM Load Windows (BG/OBJ ExtPltt, Tex, TexPltt)
 * -------------------------------------------------------------------------- */

void GX_BeginLoadBGExtPltt(void) {
    ds_ptr st = DS_ADDR(sSubBGExtPltt);
    DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) & ~0x40000000u);
    u16 bank = gx_reset_bank_for_x(DS_ADDR(data_02115376));
    DS_FIELD_W(s32, st, EXTPLTT_BG_BANK, (s32)bank);
    switch (bank) {
        case 0x10u:
            DS_FIELD_W(u32, st, EXTPLTT_BG_ADDR, 0x06880000u);
            DS_FIELD_W(u32, st, EXTPLTT_BG_OFFSET, 0u);
            break;
        case 0x40u:
            DS_FIELD_W(u32, st, EXTPLTT_BG_ADDR, 0x06894000u);
            DS_FIELD_W(u32, st, EXTPLTT_BG_OFFSET, 0x4000u);
            break;
        case 0x20u:
        case 0x60u:
            DS_FIELD_W(u32, st, EXTPLTT_BG_ADDR, 0x06890000u);
            DS_FIELD_W(u32, st, EXTPLTT_BG_OFFSET, 0u);
            break;
        default:
            break;
    }
}

void GX_LoadBGExtPltt(s32 src, s32 dst_slot_addr, s32 size) {
    ds_ptr st  = DS_ADDR(sSubBGExtPltt);
    ds_ptr dst = DS_FIELD_R(u32, st, EXTPLTT_BG_ADDR) + (u32)dst_slot_addr - DS_FIELD_R(u32, st, EXTPLTT_BG_OFFSET);
    gx_dma_or_cpu_copy32((ds_ptr)src, dst, (u32)size);
}

void GX_EndLoadBGExtPltt(void) {
    ds_ptr st = DS_ADDR(sSubBGExtPltt);
    GX_SetBankForBGExtPltt(DS_FIELD_R(s32, st, EXTPLTT_BG_BANK));
    DS_FIELD_W(s32, st, EXTPLTT_BG_BANK, 0);
    DS_FIELD_W(u32, st, EXTPLTT_BG_ADDR, 0u);
    DS_FIELD_W(u32, st, EXTPLTT_BG_OFFSET, 0u);
}

void GX_BeginLoadOBJExtPltt(void) {
    ds_ptr st = DS_ADDR(sSubBGExtPltt);
    DS_MMIO_W32(DS_REG_DISPCNT, DS_MMIO_R32(DS_REG_DISPCNT) & ~0x80000000u);
    u16 bank = gx_reset_bank_for_x(DS_ADDR(data_02115378));
    DS_FIELD_W(s32, st, EXTPLTT_OBJ_BANK, (s32)bank);
    switch (bank) {
        case 0x20u:
            DS_FIELD_W(u32, st, EXTPLTT_OBJ_ADDR, 0x06890000u);
            break;
        case 0x40u:
            DS_FIELD_W(u32, st, EXTPLTT_OBJ_ADDR, 0x06894000u);
            break;
        default:
            break;
    }
}

void GX_LoadOBJExtPltt(s32 src, s32 dst_slot_addr, s32 size) {
    ds_ptr st  = DS_ADDR(sSubBGExtPltt);
    ds_ptr dst = DS_FIELD_R(u32, st, EXTPLTT_OBJ_ADDR) + (u32)dst_slot_addr;
    gx_dma_or_cpu_copy32((ds_ptr)src, dst, (u32)size);
}

void GX_EndLoadOBJExtPltt(void) {
    ds_ptr st = DS_ADDR(sSubBGExtPltt);
    gx_set_bank_for_obj_ext_pltt(DS_FIELD_R(s32, st, EXTPLTT_OBJ_BANK));
    DS_FIELD_W(s32, st, EXTPLTT_OBJ_BANK, 0);
    DS_FIELD_W(u32, st, EXTPLTT_OBJ_ADDR, 0u);
}

void GXS_BeginLoadBGExtPltt(void) {
    DS_MMIO_W32(DS_REG_DISPCNT_SUB, DS_MMIO_R32(DS_REG_DISPCNT_SUB) & ~0x40000000u);
    u16 bank = gx_reset_bank_for_x(DS_ADDR(data_0211537e));
    DS_FIELD_W(s32, DS_ADDR(sSubBGExtPltt), EXTPLTT_SUB_BG, (s32)bank);
}

void GXS_LoadBGExtPltt(s32 src, s32 dst_slot_addr, s32 size) {
    gx_dma_or_cpu_copy32((ds_ptr)src, 0x06898000u + (u32)dst_slot_addr, (u32)size);
}

void GXS_EndLoadBGExtPltt(void) {
    ds_ptr st = DS_ADDR(sSubBGExtPltt);
    GX_SetBankForSubBGExtPltt(DS_FIELD_R(s32, st, EXTPLTT_SUB_BG));
    DS_FIELD_W(s32, st, EXTPLTT_SUB_BG, 0);
}

void GXS_BeginLoadOBJExtPltt(void) {
    DS_MMIO_W32(DS_REG_DISPCNT_SUB, DS_MMIO_R32(DS_REG_DISPCNT_SUB) & ~0x80000000u);
    u16 bank = gx_reset_bank_for_x(DS_ADDR(data_02115380));
    DS_FIELD_W(s32, DS_ADDR(sSubBGExtPltt), EXTPLTT_SUB_OBJ, (s32)bank);
}

void GXS_LoadOBJExtPltt(s32 src, s32 dst_slot_addr, s32 size) {
    gx_dma_or_cpu_copy32((ds_ptr)src, 0x068A0000u + (u32)dst_slot_addr, (u32)size);
}

void GXS_EndLoadOBJExtPltt(void) {
    ds_ptr st = DS_ADDR(sSubBGExtPltt);
    gx_set_bank_for_sub_obj_ext_pltt(DS_FIELD_R(s32, st, EXTPLTT_SUB_OBJ));
    DS_FIELD_W(s32, st, EXTPLTT_SUB_OBJ, 0);
}

void GX_BeginLoadTex(void) {
    u16    bank    = gx_reset_bank_for_x(DS_ADDR(data_02115370));
    ds_ptr clr     = DS_ADDR(sClrImg);
    ds_ptr tbl_va  = DS_ADDR(sTexStartAddrTable);
    u32    idx     = (u32)bank & 0xFu;
    u16    a0, a1, sz1;

    if (*DS_PTR(const u16, tbl_va + 6u) != 0u) {
        a0  = *DS_PTR(const u16, tbl_va + idx * 6u + 0u);
        a1  = *DS_PTR(const u16, tbl_va + idx * 6u + 2u);
        sz1 = *DS_PTR(const u16, tbl_va + idx * 6u + 4u);
    } else {
        a0  = k_tex_start_addr_table[idx][0];
        a1  = k_tex_start_addr_table[idx][1];
        sz1 = k_tex_start_addr_table[idx][2];
    }

    DS_FIELD_W(s32, clr, CLRIMG_TEX_BANK, (s32)bank);
    DS_FIELD_W(u32, clr, CLRIMG_TEX_ADDR, (u32)a0 << 12);
    DS_FIELD_W(u32, clr, CLRIMG_TEX_ADDR2, (u32)a1 << 12);
    DS_FIELD_W(u32, clr, CLRIMG_TEX_SIZE1, (u32)sz1 << 12);
}

void GX_LoadTex(ds_ptr src, u32 dst_slot_addr, u32 size) {
    ds_ptr clr    = DS_ADDR(sClrImg);
    u32    second = DS_FIELD_R(u32, clr, CLRIMG_TEX_ADDR2);
    u32    base1  = DS_FIELD_R(u32, clr, CLRIMG_TEX_ADDR);
    u32    size1  = DS_FIELD_R(u32, clr, CLRIMG_TEX_SIZE1);
    ds_ptr dest;

    if (second == 0u || dst_slot_addr + size <= size1) {
        dest = base1 + dst_slot_addr;
    } else if (dst_slot_addr >= size1) {
        dest = second + dst_slot_addr - size1;
    } else {
        u32 n = size1 - dst_slot_addr;
        gx_dma_or_cpu_copy32_thresh(src, base1 + dst_slot_addr, n);
        gx_dma_or_cpu_copy32(src + n, second, size - n);
        return;
    }
    gx_dma_or_cpu_copy32(src, dest, size);
}

void GX_EndLoadTex(void) {
    ds_ptr clr = DS_ADDR(sClrImg);
    func_020ca040(DS_FIELD_R(s32, clr, CLRIMG_TEX_BANK));
    DS_FIELD_W(u32, clr, CLRIMG_TEX_SIZE1, 0u);
    DS_FIELD_W(u32, clr, CLRIMG_TEX_ADDR2, 0u);
    DS_FIELD_W(u32, clr, CLRIMG_TEX_ADDR, 0u);
    DS_FIELD_W(s32, clr, CLRIMG_TEX_BANK, 0);
}

void GX_BeginLoadTexPltt(void) {
    u16    bank   = gx_reset_bank_for_x(DS_ADDR(data_02115372));
    ds_ptr clr    = DS_ADDR(sClrImg);
    ds_ptr tbl_va = DS_ADDR(sTexPlttStartAddrTable);
    u32    idx    = ((u32)bank >> 4) & 7u;
    u16    addr_hi;

    if (*DS_PTR(const u16, tbl_va + 2u) != 0u) {
        addr_hi = *DS_PTR(const u16, tbl_va + idx * 2u);
    } else {
        addr_hi = k_tex_pltt_start_addr_table[idx];
    }

    DS_FIELD_W(s32, clr, CLRIMG_TEX_PLTT_BANK, (s32)bank);
    DS_FIELD_W(u32, clr, CLRIMG_TEX_PLTT_ADDR, (u32)addr_hi << 12);
}

void GX_LoadTexPltt(s32 src, s32 dst_slot_addr, s32 size) {
    ds_ptr clr = DS_ADDR(sClrImg);
    ds_ptr dst = DS_FIELD_R(u32, clr, CLRIMG_TEX_PLTT_ADDR) + (u32)dst_slot_addr;
    gx_dma_or_cpu_copy32((ds_ptr)src, dst, (u32)size);
}

void GX_EndLoadTexPltt(void) {
    ds_ptr clr = DS_ADDR(sClrImg);
    func_020ca218(DS_FIELD_R(s32, clr, CLRIMG_TEX_PLTT_BANK));
    DS_FIELD_W(s32, clr, CLRIMG_TEX_PLTT_BANK, 0);
    DS_FIELD_W(u32, clr, CLRIMG_TEX_PLTT_ADDR, 0u);
}

static void gx_begin_load_clear_image(void) {
    ds_ptr clr  = DS_ADDR(sClrImg);
    u16    bank = gx_reset_bank_for_x(DS_ADDR(data_02115374));
    DS_FIELD_W(s32, clr, CLRIMG_BANK, (s32)bank);
    switch (bank) {
        case 0x02u:
        case 0x03u:
            DS_FIELD_W(u32, clr, CLRIMG_ADDR, 0x06800000u);
            break;
        case 0x08u:
        case 0x0Cu:
            DS_FIELD_W(u32, clr, CLRIMG_ADDR, 0x06840000u);
            break;
        case 0x01u:
            DS_FIELD_W(u32, clr, CLRIMG_ADDR, 0x067E0000u);
            break;
        case 0x04u:
            DS_FIELD_W(u32, clr, CLRIMG_ADDR, 0x06820000u);
            break;
        default:
            break;
    }
}

static void gx_end_load_clear_image(void) {
    ds_ptr clr = DS_ADDR(sClrImg);
    gx_set_bank_for_clear_image(DS_FIELD_R(s32, clr, CLRIMG_BANK));
    DS_FIELD_W(s32, clr, CLRIMG_BANK, 0);
    DS_FIELD_W(u32, clr, CLRIMG_ADDR, 0u);
}

/* --------------------------------------------------------------------------
 * 3D Geometry Engine (G3 / G3X / G3i)
 * -------------------------------------------------------------------------- */

void ds_g3x_init(void) {
    /* G3X_ClearFifo */
    for (u32 i = 0u; i < 128u; i++) {
        DS_MMIO_W32(DS_REG_GXFIFO, 0u);
    }
    while ((DS_MMIO_R32(DS_REG_GXSTAT) & 0x08000000u) != 0u) {
    }

    DS_MMIO_W32(DS_REG_RDLINES_COUNT, 0u);
    DS_MMIO_W16(DS_REG_DISP3DCNT, 0u);
    DS_MMIO_W32(DS_REG_GXSTAT, 0u);
    DS_MMIO_W32(0x04000010u, 0u);

    u16 disp3d = DS_MMIO_R16(DS_REG_DISP3DCNT);
    disp3d     = (u16)((disp3d & ~0x3000u) | 0x0010u);
    DS_MMIO_W16(DS_REG_DISP3DCNT, (u16)(disp3d & 0xCFFBu));

    u32 gxstat = DS_MMIO_R32(DS_REG_GXSTAT);
    gxstat |= 0x8000u;
    gxstat = (gxstat & ~0xC0000000u) | 0x80000000u;
    DS_MMIO_W32(DS_REG_GXSTAT, gxstat);

    /* G3X_InitMtxStack */
    DS_MMIO_W32(DS_REG_GXSTAT, DS_MMIO_R32(DS_REG_GXSTAT) | 0x8000u);
    u32 stat_now = DS_MMIO_R32(DS_REG_GXSTAT);
    u32 pv_level = (stat_now & 0x1F00u) >> 8;
    u32 pj_level = (stat_now & 0x2000u) >> 13;
    DS_MMIO_W32(DS_REG_MTX_MODE, 3u);
    DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0u);
    DS_MMIO_W32(DS_REG_MTX_MODE, 0u);
    if (pj_level != 0u) {
        DS_MMIO_W32(DS_REG_MTX_POP, pj_level);
    }
    DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0u);
    DS_MMIO_W32(DS_REG_MTX_MODE, 2u);
    DS_MMIO_W32(DS_REG_MTX_POP, pv_level);
    DS_MMIO_W32(DS_REG_MTX_IDENTITY, 0u);

    /* ClearColor & Fog defaults */
    DS_MMIO_W32(DS_REG_CLEAR_COLOR, 0u);
    DS_MMIO_W16(DS_REG_CLEAR_DEPTH, 0x7FFFu);
    DS_MMIO_W16(0x04000356u, 0u);
    DS_MMIO_W32(0x04000358u, 0u);
    DS_MMIO_W16(DS_REG_FOG_OFFSET, 0u);
    DS_MMIO_W16(DS_REG_BG0CNT, (u16)(DS_MMIO_R16(DS_REG_BG0CNT) & ~3u));

    /* G3X_InitTable */
    s32 dma = DS_GLOBAL(s32, GXi_DmaId);
    gx_dma_fill32(dma, DS_REG_ALPHTEST_REF, 0u, 0x10u);
    gx_dma_fill32(dma, DS_REG_FOG_TABLE, 0u, 0x60u);
    for (u32 i = 0u; i < 32u; i++) {
        DS_MMIO_W32(DS_REG_TOON_TABLE, 0u);
    }

    DS_MMIO_W32(DS_REG_ALPHA_TEST + 0u, 0x001F0080u);
    DS_MMIO_W32(DS_REG_ALPHA_TEST + 4u, 0u);
    DS_MMIO_W32(DS_REG_ALPHA_TEST + 8u, 0u);
}

void G3_LoadMtx43(s32 mtx_va) {
    DS_MMIO_W32(DS_REG_GXFIFO, 0x17u);
    MIi_CpuSend32((ds_ptr)mtx_va, DS_REG_GXFIFO, 48u);
}

void G3_MultMtx43(s32 mtx_va) {
    DS_MMIO_W32(DS_REG_GXFIFO, 0x19u);
    MIi_CpuSend32((ds_ptr)mtx_va, DS_REG_GXFIFO, 48u);
}

void G3_MultMtx33(s32 mtx_va) {
    DS_MMIO_W32(DS_REG_GXFIFO, 0x1Au);
    MIi_CpuSend32((ds_ptr)mtx_va, DS_REG_GXFIFO, 36u);
}

void G3_Shininess(s32 tbl_va) {
    DS_MMIO_W32(DS_REG_GXFIFO, 0x34u);
    MIi_CpuSend32((ds_ptr)tbl_va, DS_REG_GXFIFO, 128u);
}

void G3X_SetClearColor(s32 rgb, s32 alpha, s16 depth, s32 poly_id, s32 fog) {
    u32 val = (u32)rgb | ((u32)alpha << 16) | ((u32)poly_id << 24);
    if (fog != 0) {
        val |= 0x8000u;
    }
    DS_MMIO_W32(DS_REG_CLEAR_COLOR, val);
    DS_MMIO_W16(DS_REG_CLEAR_DEPTH, (u16)depth);
}

void G3X_SetFog(s32 enable, s32 mode, s32 slope, s32 offset) {
    if (enable != 0) {
        DS_MMIO_W16(DS_REG_FOG_OFFSET, (u16)offset);
        u16 cur = DS_MMIO_R16(DS_REG_DISP3DCNT);
        cur     = (u16)((cur & ~0x3F40u) | (u16)((slope << 8) | (mode << 6) | 0x80));
        DS_MMIO_W16(DS_REG_DISP3DCNT, cur);
    } else {
        DS_MMIO_W16(DS_REG_DISP3DCNT, (u16)(DS_MMIO_R16(DS_REG_DISP3DCNT) & ~0x3080u));
    }
}

s32 G3X_GetClipMtx(ds_ptr mtx_out) {
    if ((DS_MMIO_R32(DS_REG_GXSTAT) & 0x08000000u) != 0u) {
        return -1;
    }
    MI_Copy64B(DS_REG_CLIPMTX_RES, mtx_out);
    return 0;
}

s32 G3X_GetVectorMtx(ds_ptr mtx_out) {
    if ((DS_MMIO_R32(DS_REG_GXSTAT) & 0x08000000u) != 0u) {
        return -1;
    }
    MI_Copy36B(DS_REG_VECMTX_RES, mtx_out);
    return 0;
}

s32 G3X_GetBoxTestResult(ds_ptr out_va) {
    u32 stat = DS_MMIO_R32(DS_REG_GXSTAT);
    if ((stat & 1u) != 0u) {
        return -1;
    }
    *DS_PTR(s32, out_va) = (s32)(stat & 2u);
    return 0;
}

void func_020cb098(s32 tbl_va) {
    for (u32 i = 0u; i < 8u; i++) {
        DS_MMIO_W32(DS_REG_FOG_TABLE + i * 4u, *DS_PTR(const u32, (ds_ptr)tbl_va + i * 4u));
    }
}

static s32 gx_vec_dot_product(ds_ptr a_va, ds_ptr b_va) {
    s32 ax = *DS_PTR(const s32, a_va + 0u);
    s32 ay = *DS_PTR(const s32, a_va + 4u);
    s32 az = *DS_PTR(const s32, a_va + 8u);
    s32 bx = *DS_PTR(const s32, b_va + 0u);
    s32 by = *DS_PTR(const s32, b_va + 4u);
    s32 bz = *DS_PTR(const s32, b_va + 8u);
    return (s32)(((s64)ax * bx + (s64)ay * by + (s64)az * bz + (1 << 11)) >> 12);
}

void G3i_LookAt_(ds_ptr cam_pos_va, ds_ptr cam_up_va, ds_ptr target_va, s32 draw, ds_ptr mtx_va) {
    ds_ptr mark     = ds_stack_mark();
    ds_ptr v_look   = ds_stack_alloc(12u);
    ds_ptr v_right  = ds_stack_alloc(12u);
    ds_ptr v_up     = ds_stack_alloc(12u);

    *DS_PTR(s32, v_look + 0u) = *DS_PTR(const s32, cam_pos_va + 0u) - *DS_PTR(const s32, target_va + 0u);
    *DS_PTR(s32, v_look + 4u) = *DS_PTR(const s32, cam_pos_va + 4u) - *DS_PTR(const s32, target_va + 4u);
    *DS_PTR(s32, v_look + 8u) = *DS_PTR(const s32, cam_pos_va + 8u) - *DS_PTR(const s32, target_va + 8u);

    VEC_Normalize(v_look, v_look);
    VEC_CrossProduct(cam_up_va, v_look, v_right);
    VEC_Normalize(v_right, v_right);
    VEC_CrossProduct(v_look, v_right, v_up);

    s32 rx = *DS_PTR(const s32, v_right + 0u);
    s32 ry = *DS_PTR(const s32, v_right + 4u);
    s32 rz = *DS_PTR(const s32, v_right + 8u);
    s32 ux = *DS_PTR(const s32, v_up + 0u);
    s32 uy = *DS_PTR(const s32, v_up + 4u);
    s32 uz = *DS_PTR(const s32, v_up + 8u);
    s32 lx = *DS_PTR(const s32, v_look + 0u);
    s32 ly = *DS_PTR(const s32, v_look + 4u);
    s32 lz = *DS_PTR(const s32, v_look + 8u);

    s32 tx = -gx_vec_dot_product(cam_pos_va, v_right);
    s32 ty = -gx_vec_dot_product(cam_pos_va, v_up);
    s32 tz = -gx_vec_dot_product(cam_pos_va, v_look);

    if (draw != 0) {
        DS_MMIO_W32(DS_REG_MTX_MODE, 2u);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)rx);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)ux);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)lx);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)ry);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)uy);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)ly);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)rz);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)uz);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)lz);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)tx);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)ty);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X3, (u32)tz);
    }

    if (mtx_va != 0u) {
        s32 *m = DS_PTR(s32, mtx_va);
        m[0]  = rx;
        m[1]  = ux;
        m[2]  = lx;
        m[3]  = ry;
        m[4]  = uy;
        m[5]  = ly;
        m[6]  = rz;
        m[7]  = uz;
        m[8]  = lz;
        m[9]  = tx;
        m[10] = ty;
        m[11] = tz;
    }

    ds_stack_restore(mark);
}

static void gx_inv_async_start(s32 denom) {
    DS_MMIO_W16(DS_REG_DIVCNT, 1u);
    DS_MMIO_W64(DS_REG_DIV_NUMER, (u64)0x1000u << 32);
    DS_MMIO_W64(DS_REG_DIV_DENOM, (u64)(u32)denom);
}

static s64 gx_inv_wait_fx64c(void) {
    while ((DS_MMIO_R16(DS_REG_DIVCNT) & 0x8000u) != 0u) {
    }
    return (s64)DS_MMIO_R64(DS_REG_DIV_RESULT);
}

static s32 gx_mul_32x64c(s32 v32, s64 v64c) {
    s64 tmp = v64c * v32 + 0x80000000LL;
    return (s32)(tmp >> 32);
}

void G3i_OrthoW_(s32 top, s32 bottom, s32 left, s32 right, s32 near_z, s32 far_z, s32 scale_w, s32 draw, ds_ptr mtx_va) {
    enum {
        FX32_ONE = 0x1000
    };

    gx_inv_async_start(right - left);

    if (draw != 0) {
        DS_MMIO_W32(DS_REG_MTX_MODE, 0u);
    }
    if (mtx_va != 0u) {
        s32 *m = DS_PTR(s32, mtx_va);
        m[1]  = 0;
        m[2]  = 0;
        m[3]  = 0;
        m[4]  = 0;
        m[6]  = 0;
        m[7]  = 0;
        m[8]  = 0;
        m[9]  = 0;
        m[11] = 0;
        m[15] = scale_w;
    }

    s64 inv_width = gx_inv_wait_fx64c();
    gx_inv_async_start(top - bottom);
    if (scale_w != FX32_ONE) {
        inv_width = (inv_width * scale_w) / FX32_ONE;
    }
    s32 m00 = gx_mul_32x64c(FX32_ONE * 2, inv_width);
    if (draw != 0) {
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, (u32)m00);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
    }
    if (mtx_va != 0u) {
        *DS_PTR(s32, mtx_va + 0u) = m00;
    }

    s64 inv_height = gx_inv_wait_fx64c();
    gx_inv_async_start(near_z - far_z);
    if (scale_w != FX32_ONE) {
        inv_height = (inv_height * scale_w) / FX32_ONE;
    }
    s32 m11 = gx_mul_32x64c(FX32_ONE * 2, inv_height);
    if (draw != 0) {
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, (u32)m11);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
    }
    if (mtx_va != 0u) {
        *DS_PTR(s32, mtx_va + 0x14u) = m11;
    }

    s64 inv_depth = gx_inv_wait_fx64c();
    if (scale_w != FX32_ONE) {
        inv_depth = (inv_depth * scale_w) / FX32_ONE;
    }
    s32 m22 = gx_mul_32x64c(FX32_ONE * 2, inv_depth);
    if (draw != 0) {
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, (u32)m22);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, 0u);
    }
    if (mtx_va != 0u) {
        *DS_PTR(s32, mtx_va + 0x28u) = m22;
    }

    s32 m30 = gx_mul_32x64c(-(right + left), inv_width);
    s32 m31 = gx_mul_32x64c(-(top + bottom), inv_height);
    s32 m32 = gx_mul_32x64c(far_z + near_z, inv_depth);
    if (draw != 0) {
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, (u32)m30);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, (u32)m31);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, (u32)m32);
        DS_MMIO_W32(DS_REG_MTX_LOAD_4X4, (u32)scale_w);
    }
    if (mtx_va != 0u) {
        s32 *m = DS_PTR(s32, mtx_va);
        m[12] = m30;
        m[13] = m31;
        m[14] = m32;
    }
}

/* --------------------------------------------------------------------------
 * GFD VRAM Transfer Dispatcher (Types 0..35)
 * -------------------------------------------------------------------------- */

void ds_gx_vram_transfer(u32 type, ds_ptr src_va, u32 dst_off, u32 size) {
    switch (type) {
        case 0u:
            GX_BeginLoadTex();
            GX_LoadTex(src_va, dst_off, size);
            GX_EndLoadTex();
            break;
        case 1u:
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt((s32)src_va, (s32)dst_off, (s32)size);
            GX_EndLoadTexPltt();
            break;
        case 2u:
            gx_begin_load_clear_image();
            gx_dma_or_cpu_copy32(src_va, DS_FIELD_R(u32, DS_ADDR(sClrImg), CLRIMG_ADDR), size);
            gx_end_load_clear_image();
            break;
        case 3u:
            gx_begin_load_clear_image();
            gx_dma_or_cpu_copy32(src_va, DS_FIELD_R(u32, DS_ADDR(sClrImg), CLRIMG_ADDR) + 0x20000u, size);
            gx_end_load_clear_image();
            break;
        case 4u:
            gx_dma_or_cpu_copy16_thresh(src_va, gx_get_bg0_char_ptr() + dst_off, size);
            break;
        case 5u:
            gx_dma_or_cpu_copy16_thresh(src_va, gx_get_bg1_char_ptr() + dst_off, size);
            break;
        case 6u:
        case 12u:
            gx_dma_or_cpu_copy16_thresh(src_va, gx_get_bg2_char_ptr() + dst_off, size);
            break;
        case 7u:
        case 13u:
            gx_dma_or_cpu_copy16_thresh(src_va, gx_get_bg3_char_ptr() + dst_off, size);
            break;
        case 8u:
            gx_dma_or_cpu_copy32_thresh(src_va, gx_get_bg0_scr_ptr() + dst_off, size);
            break;
        case 9u:
            gx_dma_or_cpu_copy32_thresh(src_va, gx_get_bg1_scr_ptr() + dst_off, size);
            break;
        case 10u:
            gx_dma_or_cpu_copy32_thresh(src_va, gx_get_bg2_scr_ptr() + dst_off, size);
            break;
        case 11u:
            gx_dma_or_cpu_copy32_thresh(src_va, gx_get_bg3_scr_ptr() + dst_off, size);
            break;
        case 14u:
            gx_dma_or_cpu_copy16_thresh(src_va, 0x05000200u + dst_off, size);
            break;
        case 15u:
            gx_dma_or_cpu_copy16_thresh(src_va, 0x05000000u + dst_off, size);
            break;
        case 16u:
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt((s32)src_va, (s32)dst_off, (s32)size);
            GX_EndLoadOBJExtPltt();
            break;
        case 17u:
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt((s32)src_va, (s32)dst_off, (s32)size);
            GX_EndLoadBGExtPltt();
            break;
        case 18u:
            gx_dma_or_cpu_copy32_thresh(src_va, 0x07000000u + dst_off, size);
            break;
        case 19u:
            gx_dma_or_cpu_copy32_thresh(src_va, 0x06400000u + dst_off, size);
            break;
        case 20u:
        case 21u:
        case 22u:
        case 23u:
            gx_dma_or_cpu_copy16_thresh(src_va, gxs_get_bg_char_ptr(type - 20u) + dst_off, size);
            break;
        case 24u:
        case 25u:
        case 26u:
        case 27u:
            gx_dma_or_cpu_copy32_thresh(src_va, gxs_get_bg_scr_ptr(type - 24u) + dst_off, size);
            break;
        case 28u:
            gx_dma_or_cpu_copy16_thresh(src_va, gxs_get_bg_char_ptr(2u) + dst_off, size);
            break;
        case 29u:
            gx_dma_or_cpu_copy16_thresh(src_va, gxs_get_bg_char_ptr(3u) + dst_off, size);
            break;
        case 30u:
            gx_dma_or_cpu_copy16_thresh(src_va, 0x05000600u + dst_off, size);
            break;
        case 31u:
            gx_dma_or_cpu_copy16_thresh(src_va, 0x05000400u + dst_off, size);
            break;
        case 32u:
            GXS_BeginLoadOBJExtPltt();
            GXS_LoadOBJExtPltt((s32)src_va, (s32)dst_off, (s32)size);
            GXS_EndLoadOBJExtPltt();
            break;
        case 33u:
            GXS_BeginLoadBGExtPltt();
            GXS_LoadBGExtPltt((s32)src_va, (s32)dst_off, (s32)size);
            GXS_EndLoadBGExtPltt();
            break;
        case 34u:
            gx_dma_or_cpu_copy32_thresh(src_va, 0x07000400u + dst_off, size);
            break;
        case 35u:
            gx_dma_or_cpu_copy32_thresh(src_va, 0x06600000u + dst_off, size);
            break;
        default:
            break;
    }
}
