/* Converted from lsw2-cpp (func_0205f1f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* NDS I/O registers (main engine 0x0400xxxx, sub engine 0x0400_1xxx) and sub-engine OAM. */
enum {
    REG_IME          = 0x04000208u,
    REG_POWCNT1      = 0x04000304u,
    REG_DISPCAPCNT   = 0x04000064u,
    REG_SWAP_BUFFERS = 0x04000540u,
    REG_DB_DISPCNT   = 0x04001000u,
    REG_DB_BG3CNT    = 0x0400100eu,
    REG_DB_BG3PA     = 0x04001030u,
    REG_DB_BG3PB     = 0x04001032u,
    REG_DB_BG3PC     = 0x04001034u,
    REG_DB_BG3PD     = 0x04001036u,
    REG_DB_BG3X      = 0x04001038u,
    REG_DB_BG3Y      = 0x0400103cu,
    OAM_SUB          = 0x07000400u
};

enum {
    POWCNT1_DISPLAY_SWAP = 0x8000u, /* bit 15: 1 = main engine on the top screen */
    VRAM_SUB_OBJ_128_D   = 0x8,     /* GX_SetBankForSubOBJ: bank D as sub OBJ */
    VRAM_SUB_BG_128_C    = 0x4      /* GX_SetBankForSubBG: bank C as sub BG */
};

typedef enum {
    BUF_Z = 0,
    BUF_W = 1
} BufMode;

void game_frame_step_dual_3d(ds_ptr arg0, ds_ptr flags) {
    u8 ime;
    u16 powcnt;
    s32 i;
    s32 j;
    s32 row_first;  /* OAM index of the first entry in grid row i */
    s32 obj_y;      /* attr0 Y coordinate of grid row i */

    /* pass 0 */
    DS_GLOBAL(s32, data_027e02a4) = 0;
    func_020ac6a8(DS_ADDR(data_027e0874), func_020aaea8() + 0x4cu);
    if (DS_FIELD_R(u8, flags, 0u) != 0u) {
        game_state_step_slot(arg0, 0);
    }
    game_state_render_slot((s32)arg0, 0);
    func_020ac7bc(DS_ADDR(data_027e0874));
    DS_MMIO_W32(REG_SWAP_BUFFERS,
                1u | ((DS_FIELD_R(u8, func_020aaea8(), 0x1b0u) != 0u ? (u32)BUF_Z : (u32)BUF_W) << 1));
    func_020ce878();

    ime = (u8)DS_MMIO_R16(REG_IME);
    DS_MMIO_W16(REG_IME, 0u);
    powcnt = DS_MMIO_R16(REG_POWCNT1);
    DS_MMIO_W16(REG_POWCNT1, (u16)(powcnt | POWCNT1_DISPLAY_SWAP));
    func_020ca724();
    GX_SetBankForSubOBJ(VRAM_SUB_OBJ_128_D);
    DS_MMIO_W32(REG_DISPCAPCNT, 0x80320010u);  /* enable, 256x192, write block C, EVA 16 */
    DS_MMIO_W32(REG_DB_DISPCNT, 0x11025u);     /* display on, OBJ on, bitmap OBJ 256 wide, mode 5 */
    for (i = 0; i < 3; i++) {
        obj_y     = i * 64;
        row_first = i * 4;
        for (j = 0; j < 4; j++) {
            ds_ptr entry_va = OAM_SUB + (u32)(row_first + j) * 8u;
            /* attr0: Y, bitmap OBJ mode (0x0c00); attr1: X = j * 64, size 64x64 (0xc000) */
            DS_FIELD_W(u32, entry_va, 0u,
                       (u32)obj_y | ((u32)(j * 64) << 16) | 0xc0000c00u);
            /* attr2: tile = (y / 8) * 32 + x / 8, alpha 15 (0xf000) */
            DS_FIELD_W(u16, entry_va, 4u,
                       (u16)((u32)(i * 0x100 + j * 8) | 0xf000u));
        }
    }
    (void)DS_MMIO_R16(REG_IME);
    DS_MMIO_W16(REG_IME, ime);

    /* pass 1 */
    DS_GLOBAL(s32, data_027e02a4) = 1;
    func_020ac6a8(DS_ADDR(data_027e0874), func_020aaea8() + 0x4cu);
    if (DS_FIELD_R(u8, flags, 1u) != 0u) {
        game_state_step_slot(arg0, 1);
    }
    game_state_render_slot((s32)arg0, 1);
    func_020ac7bc(DS_ADDR(data_027e0874));
    DS_MMIO_W32(REG_SWAP_BUFFERS,
                1u | ((DS_FIELD_R(u8, func_020aaea8(), 0x1b0u) != 0u ? (u32)BUF_Z : (u32)BUF_W) << 1));
    func_020ce878();

    ime = (u8)DS_MMIO_R16(REG_IME);
    DS_MMIO_W16(REG_IME, 0u);
    powcnt = DS_MMIO_R16(REG_POWCNT1);
    DS_MMIO_W16(REG_POWCNT1, (u16)(powcnt & (u16)~POWCNT1_DISPLAY_SWAP));
    func_020ca738();
    GX_SetBankForSubBG(VRAM_SUB_BG_128_C);
    DS_MMIO_W32(REG_DISPCAPCNT, 0x80330010u);  /* enable, 256x192, write block D, EVA 16 */
    DS_MMIO_W32(REG_DB_DISPCNT, 0x10805u);     /* display on, BG3 on, mode 5 */
    DS_MMIO_W16(REG_DB_BG3PA, 0x100u);
    DS_MMIO_W16(REG_DB_BG3PB, 0u);
    DS_MMIO_W16(REG_DB_BG3PC, 0u);
    DS_MMIO_W16(REG_DB_BG3PD, 0x100u);
    DS_MMIO_W32(REG_DB_BG3X, 0u);
    DS_MMIO_W32(REG_DB_BG3Y, 0u);
    /* keep priority and mosaic (0x43); 256x256 (0x4000) direct-colour bitmap (0x84) */
    powcnt = DS_MMIO_R16(REG_DB_BG3CNT);
    DS_MMIO_W16(REG_DB_BG3CNT, (u16)((powcnt & 0x43u) | 0x84u | 0x4000u));
    (void)DS_MMIO_R16(REG_IME);
    DS_MMIO_W16(REG_IME, ime);
}
