/* Converted from lsw2-cpp (func_020be6dc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020be6dc (140 bytes).
 *
 * The object fields are read through volatile pointers: the original issues
 * the three loads of the else branch in the order 0x74, 0x08, 0x0c and the
 * compiler must not sink or reorder them.  The two 64-bit products are
 * truncated to 32 bits before the second shift, which is what the original
 * does (the high half of the shifted product is dropped).
 */

void func_020be6dc(ds_ptr arg0, ds_ptr arg1) {
    s32 var_r1;
    volatile s32 *f = DS_PTR(volatile s32, arg0);
    volatile s32 *g = DS_PTR(volatile s32, arg1);

    if (f[4] != 0) {
        var_r1 = (f[3] - f[2]) >> 12;
    } else {
        s32 t  = g[29];
        s32 pa = (s32) (((s64) f[2] * t + 0x800) >> 12);
        s32 pc = (s32) (((s64) f[3] * t + 0x800) >> 12);
        var_r1 = (pc >> 12) - (pa >> 12);
    }
    DS_FIELD_W(s32, DS_ADDR(data_0210e1f8),
               (u32)DS_FIELD_R(s32, arg1, 0x4C) << 0x2,
               FX_Div(f[5] - g[27], var_r1 << 12));
}
