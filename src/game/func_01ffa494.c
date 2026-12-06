/* Converted from lsw2-cpp (func_01ffa494) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/*
 * H-blank interrupt handler (installed by func_02060618 via
 * OS_SetIrqFunction(2, func_01ffa494)).
 */
enum {
    LAST_VISIBLE_LINE  = 0xBF,   /* 191: last drawn line */
    DTCM_SYSRV_OFFSET  = 0x3FC0, /* system area at the end of DTCM */
    INTR_CHECK_BUF_OFF = 0x38,   /* IRQ check flags within it */
    IRQ_HBLANK         = 2,      /* H-blank interrupt mask bit */
    WORDS_PER_LINE     = 4,
};

static inline void set_irq_check(u32 mask) {
    DS_FIELD_R(u32, DS_ADDR(SDK_AUTOLOAD_DTCM_START), DTCM_SYSRV_OFFSET + INTR_CHECK_BUF_OFF) |= mask;
}

void func_01ffa494(void) {
    s32 line = (s32)DS_MMIO_R16(DS_REG_VCOUNT);

    if (line > LAST_VISIBLE_LINE) {
        set_irq_check(IRQ_HBLANK);
        return;
    }
    {
        s32 i      = (line + 1) * WORDS_PER_LINE;
        s32 *src   = DS_PTR(s32, DS_GLOBAL(ds_ptr, data_027e0390)) + i;
        ds_ptr va  = DS_GLOBAL(ds_ptr, data_027e038c);
        if (va >= 0x04000000u && va < 0x04002000u) {
            DS_MMIO_W32(va + 0u, (u32) src[0]);
            DS_MMIO_W32(va + 4u, (u32) src[1]);
            DS_MMIO_W32(va + 8u, (u32) src[2]);
            DS_MMIO_W32(va + 12u, (u32) src[3]);
        } else {
            s32 *dst = DS_PTR(s32, va);
            dst[0]   = src[0];
            dst[1]   = src[1];
            dst[2]   = src[2];
            dst[3]   = src[3];
        }
    }
    set_irq_check(IRQ_HBLANK);
}
