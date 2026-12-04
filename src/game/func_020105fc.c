/* Converted from lsw2-cpp (func_020105fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020105fc (72 bytes).
 * Names and types are inferred from the binary.
 */

void func_020105fc(ds_ptr arg0) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr sp0 = ds_stack_alloc((u32)sizeof(s32));

    do {
    } while (G3X_GetBoxTestResult(sp0) != 0);
    DS_FIELD_W(u16, arg0, 0x1A8, (u16)(DS_FIELD_R(u16, arg0, 0x1A8) & ~4u));
    if (DS_FIELD_R(s32, sp0, 0) == 0) {
        DS_FIELD_W(u16, arg0, 0x1A8, (u16)(DS_FIELD_R(u16, arg0, 0x1A8) | 8u));
    }
    ds_stack_restore(mark);
}
