/* Converted from lsw2-cpp (func_0205268c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205268c (80 bytes).
 * Names and types are inferred from the binary.
 */
s32 func_0205268c(ds_ptr arg0, s32 arg1, s32 arg2) {
    s16 *p = DS_PTR(s16, arg0);
    s32 a;
    s32 b;
    s32 c;
    ds_ptr mark   = ds_stack_mark();
    ds_ptr sp0_va = ds_stack_alloc((u32) (3 * sizeof(s32)));
    s32 *sp0      = DS_PTR(s32, sp0_va);

    a      = p[0] << 0xC;
    c      = p[2] << 0xC;
    b      = p[1] << 0xC;
    sp0[0] = a;
    sp0[1] = b;
    sp0[2] = c;
    func_02094930(DS_ADDR(data_021093b0), sp0_va, arg2, arg0 + 8);
    ds_stack_restore(mark);
    return 0;
}
