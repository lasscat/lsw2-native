/*
 * Pure native C11 rewrite of func_02001070 (0x02001070, 20 B guard prologue).
 *
 * ARM disassembly (_dsd_gap@main_57.s):
 *     cmp r2, #0x10
 *   .L_02001074:
 *     blt .L_02001074     ; assertion spin if len < 16
 *     mov ip, #0x10
 *     cmp ip, #0x10
 *   .L_02001080:
 *     bne .L_02001080     ; always false (16 == 16)
 *     ; falls directly through into func_02001084(dst, src, len, coeff, hist)
 */
#include "ds_compat.h"
#include "game_protos.h"

void func_02001070(ds_ptr dst, ds_ptr src, u32 len, ds_ptr coeff, ds_ptr hist) {
    if ((s32)len < 16) {
        for (;;) {
        }
    }
    func_02001084(dst, src, len, coeff, hist);
}
