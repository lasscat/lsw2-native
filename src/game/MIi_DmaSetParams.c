/* Converted from lsw2-cpp (MIi_DmaSetParams) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    REG_DMA0SAD_ADDR       = 0x040000B0, /* DMA0 source address register */
    DMA_CHANNEL_REG_STRIDE = 12,   /* SAD, DAD, CNT words per channel */
};

/*
 * Programs DMA channel dmaNo: writes the source address, destination address
 * and control word (count | mode flags, as built by the MI_Dma* callers) to
 * that channel's SAD/DAD/CNT registers, with interrupts disabled around the
 * three writes.
 */
void MIi_DmaSetParams(u32 dmaNo, u32 src, u32 dest, u32 ctrl) {
    u32 enabled = OS_DisableInterrupts();
    u32 base    = (u32) (REG_DMA0SAD_ADDR + dmaNo * DMA_CHANNEL_REG_STRIDE);
    DS_MMIO_W32(base, src);
    DS_MMIO_W32(base + 4u, dest);
    DS_MMIO_W32(base + 8u, ctrl);
    (void) OS_RestoreInterrupts(enabled);
}
