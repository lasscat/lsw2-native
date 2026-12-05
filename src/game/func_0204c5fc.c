/* Converted from lsw2-cpp (func_0204c5fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0204c5fc (88 bytes).
 * Names and types are inferred from the binary.
 *
 * Frozen game call set (two direct calls, in ARM order):
 *   func_020accac (sp+8, arg1, sp+0, arg2)
 *   func_0204c654 (arg0, sp+8)
 * The six words at arg0..arg0+0x18 are cleared first; the two stack buffers
 * are then prepared at DS addresses (sp at +0, sp8 at +8).
 */

ds_ptr func_0204c5fc(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_ptr p;
    ds_ptr mark;
    ds_ptr base;
    ds_ptr sp;
    ds_ptr sp8;
    s16 *half;

    p = arg0;
    do {
        DS_FIELD_W(s32, p, 0, 0);
        p = (ds_ptr) ((u32) p + 4u);
    } while ((u32) p < (u32) arg0 + 0x18u);

    mark = ds_stack_mark();
    base = ds_stack_alloc(0x50u);
    sp = base;
    sp8 = (ds_ptr) ((u32) base + 8u);
    half = DS_PTR(s16, sp);
    half[0] = 0;
    half[1] = 0;
    half[2] = 0;
    func_020accac(sp8, (ds_ptr) arg1, sp, (ds_ptr) arg2);
    func_0204c654(arg0, sp8);
    ds_stack_restore(mark);
    return arg0;
}
