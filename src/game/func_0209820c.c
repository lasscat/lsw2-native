/* Converted from lsw2-cpp (func_0209820c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0209820c.
 * Fills a small record: three byte fields plus a 4-byte name copied from
 * the 4th argument.  The 5th argument is passed on the stack.
 */
void func_0209820c(s32 a0, u8 a1, u8 a2, ds_ptr a3_va, u8 a4) {
    u32 i;
    DS_FIELD_W(u8, (ds_ptr)a0, 0x2c, a4);
    DS_FIELD_W(u8, (ds_ptr)a0, 0x1e, a1);
    DS_FIELD_W(u8, (ds_ptr)a0, 0x2e, a2);
    for (i = 0; i < 4; i++) {
        DS_FIELD_W(u8, (ds_ptr)a0, i + 0x2f, DS_FIELD_R(u8, a3_va, i));
    }
}
