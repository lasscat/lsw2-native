/* Converted from lsw2-cpp (func_0208d874) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0208d874(s32 arg0, ds_ptr arg1_va) {
    u16 *arg1 = (arg1_va != 0u) ? DS_PTR(u16, arg1_va) : NULL;
    s32 temp_r0;
    u32 var_r4;
    u8 var_r5;

    var_r4 = 0;
    var_r5 = 0;
    if (*arg1 != 0xFA) {
        do {
            temp_r0 = func_0208d710(arg1[var_r5]);
            var_r5 += 1;
            var_r4 |= temp_r0;
        } while (arg1[var_r5] != 0xFA);
    }
    return func_0208d7d4(arg0, var_r4);
}
