/* Converted from lsw2-cpp (func_01ffd4c8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    REG_DMA0SAD        = 0x040000B0, /* channel 0 source register */
    DMA_CHANNEL_STRIDE = 12,  /* SAD, DAD, CNT words per channel */
    /* enable, fixed source and destination, one unit */
    DMA_DUMMY_CNT = 0x81400001,
};

/*
 * Programs one DMA channel with interrupts disabled: writes the source,
 * destination and control words (callers MI_DmaCopy16/32 pass the unit
 * count ORed with the enable/width bits), then reads channel 0's source
 * register twice. When the channel is 0, a one-unit fixed-address
 * transfer of zero to zero is started right after.
 */
void func_01ffd4c8(u32 ch, u32 src, u32 dst, u32 ctrl) {
    u32 saved = OS_DisableInterrupts();
    u32 base  = (u32) REG_DMA0SAD + ch * (u32) DMA_CHANNEL_STRIDE;
    u32 dummy;

    DS_MMIO_W32(base + 0u, src);
    DS_MMIO_W32(base + 4u, dst);
    DS_MMIO_W32(base + 8u, ctrl);
    dummy = DS_MMIO_R32(REG_DMA0SAD);
    dummy = DS_MMIO_R32(REG_DMA0SAD);
    if (ch == 0u) {
        DS_MMIO_W32(base + 0u, 0u);
        DS_MMIO_W32(base + 4u, 0u);
        DS_MMIO_W32(base + 8u, (u32) DMA_DUMMY_CNT);
    }
    DS_UNUSED(dummy);
    OS_RestoreInterrupts(saved);
}
