/* Converted from lsw2-cpp (func_02098440) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x02098440.
 * Looks up a 16-bit value in a table and converts it to 16.16 fixed point
 * (value * 65536 / 360).  The division by 360 is done with the compiler's
 * magic-number multiply.
 */
void func_02098440(ds_ptr out_va, u32 idx) {
    u16 *out = (out_va != 0u) ? DS_PTR(u16, out_va) : NULL;
    s32 v = DS_FIELD_R(u16, DS_ADDR(data_020f72a8), idx << 1);
    *out  = (u16) ((v << 16) / 360);
}
