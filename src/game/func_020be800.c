/* Converted from lsw2-cpp (func_020be800) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x020be800 (140 bytes).
 *
 * Fixed point interpolation of a request value.  The object fields are
 * read through volatile pointers: the original issues the loads of the
 * else branch in the order 0x74, 0x08, 0x0c and the compiler must not
 * sink or reorder them.  The two 64 bit products are truncated to 32
 * bits before the second shift, which is what the original does.
 */

void func_020be800(ds_ptr arg0, ds_ptr arg1) {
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
    DS_FIELD_W(s32, DS_ADDR(data_0210e2f8),
               (u32)DS_FIELD_R(s32, arg1, 0x4C) << 0x2,
               FX_Div(f[5] - g[12], var_r1 << 12));
}
