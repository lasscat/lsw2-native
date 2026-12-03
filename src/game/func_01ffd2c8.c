/*
 * Pure native C11 rewrite of func_01ffd2c8 (0x01ffd2c8, 92 B ITCM hand-asm).
 *
 * NitroSDK ARM9 OS_IrqHandler:
 *   1. Return immediately if IME (0x04000208) is 0.
 *   2. Compute `pending = IE & IF` (0x04000210 & 0x04000214); return if 0.
 *   3. Select the lowest set bit (matching the ARM `clz`/`bics` strip loop),
 *      acknowledge it in IF, invoke `OS_IRQTable[bit]`, then tail-call
 *      `func_01ffd324` (`OS_IrqHandler_ThreadSwitch`).
 */
#include "ds_compat.h"
#include "game_protos.h"

void func_01ffd2c8(void) {
    if (DS_MMIO_R32(DS_REG_IME) == 0u) {
        return;
    }

    u32 ie      = DS_MMIO_R32(DS_REG_IE);
    u32 irqf    = DS_MMIO_R32(DS_REG_IF);
    u32 pending = ie & irqf;
    if (pending == 0u) {
        return;
    }

    /* Lowest pending IRQ bit (identical to ARM `clz` loop stripping MSBs). */
    u32 bit = 0u;
    while (((pending >> bit) & 1u) == 0u) {
        bit += 1u;
    }
    DS_MMIO_W32(DS_REG_IF, 1u << bit);

    ds_ptr handler_va = DS_PTR(ds_ptr, DS_ADDR(OS_IRQTable))[bit];
    if (handler_va != 0u) {
        DS_ICALL0(handler_va, void (*)(void));
    }

    func_01ffd324();
}
