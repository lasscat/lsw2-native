/* Converted from lsw2-cpp (func_0205e938) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Reconstructed from USA ARM9 at 0x0205e938 (76 bytes).
 * Names and types are inferred from the binary.
 */

void func_0205e938(ds_ptr arg0, s32 arg1, u32 arg2, s32 arg3) {
    s32 var_r8;
    u32 var_r4;
    s32 var_r5;

    var_r5 = DS_FIELD_R(u16, arg0, 6);
    var_r8 = arg1;
    var_r4 = 0;
    if (arg2 == 0) {
        return;
    }
    do {
        func_0205e984(arg0, var_r8, var_r5, arg3);
        var_r4 += 1;
        var_r5 += 1;
        var_r8 += 0xC;
    } while (var_r4 < arg2);
}
