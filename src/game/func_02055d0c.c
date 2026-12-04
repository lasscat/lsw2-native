/*
 * Pure native C11 rewrite of func_02055d0c (0x02055d0c).
 * ARM disassembly (_dsd_gap@main_193.s):
 *   Copies `size` bytes of halfwords from `src` to both `dst1` and `dst2`.
 */
#include "ds_compat.h"
#include "game_protos.h"

void func_02055d0c(ds_ptr src, ds_ptr dst1, ds_ptr dst2, s32 size) {
    s32 off;
    for (off = 0; off < size; off += 2) {
        u16 val = DS_FIELD_R(u16, src, (u32)off);
        DS_FIELD_W(u16, dst1, (u32)off, val);
        DS_FIELD_W(u16, dst2, (u32)off, val);
    }
}
