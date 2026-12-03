/* Converted from lsw2-cpp (MIi_DmaSetParams_wait_noInt) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    DMA0_SRC_ADDR      = 0x040000B0, /* first DMA channel register block (src, dest, control) */
    DMA_CHANNEL_STRIDE = 12,    /* bytes per channel block: 3 words */
    DMA_DUMMY_CONTROL  = 0x81400001, /* enabled, fixed src/dest, 1 unit */
};

/*
 * Programs DMA channel dmaNo with source, destination and control words.
 * The three writes are followed by two reads of the channel-0 source
 * register as a wait. If dmaNo is 0, the channel is then rewritten with a
 * 1-unit dummy transfer (src 0, dest 0) and waited on the same way.
 * Callers: MI_DmaFill16/32.
 */
void MIi_DmaSetParams_wait_noInt(u32 dmaNo, ds_ptr src, ds_ptr dest, u32 cnt) {
    u32 base = (u32) (DMA0_SRC_ADDR + dmaNo * DMA_CHANNEL_STRIDE);
    u32 dummy;

    DS_MMIO_W32(base, src);
    DS_MMIO_W32(base + 4u, dest);
    DS_MMIO_W32(base + 8u, cnt);

    dummy = DS_MMIO_R32(DMA0_SRC_ADDR);
    dummy = DS_MMIO_R32(DMA0_SRC_ADDR);

    if (dmaNo == 0) {
        DS_MMIO_W32(base, 0);
        DS_MMIO_W32(base + 4u, 0);
        DS_MMIO_W32(base + 8u, DMA_DUMMY_CONTROL);
    }

    dummy = DS_MMIO_R32(DMA0_SRC_ADDR);
    dummy = DS_MMIO_R32(DMA0_SRC_ADDR);
    (void) dummy;
}
