/*
 * Pure native C11 rewrite of func_02000e0c (0x02000e0c, 20 B guard prologue).
 *
 * ARM disassembly (_dsd_gap@main_57.s):
 *     cmp r2, #0x0
 *   .L_02000e10:
 *     beq .L_02000e10     ; assertion spin if len == 0
 *     mov ip, #0x10
 *     cmp ip, #0x10
 *   .L_02000e1c:
 *     bne .L_02000e1c     ; always false (16 == 16)
 *     ; falls directly through into func_02000e20(dst, src, len, coeff, hist)
 */
#include "ds_compat.h"
#include "game_protos.h"

void func_02000e0c(ds_ptr dst, ds_ptr src, u32 len, ds_ptr coeff, ds_ptr hist) {
    if (len == 0u) {
        for (;;) {
        }
    }
    func_02000e20(dst, src, len, coeff, hist);
}
