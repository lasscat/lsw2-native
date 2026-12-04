/* Converted from lsw2-cpp (func_02029428) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_02029428(s32 arg0) {
    s32 temp_r0;
    s32 var_r1;

    if (arg0 == 0) {
        return;
    }
    temp_r0 = func_0205e80c(0x10, 1, 4);
    var_r1  = temp_r0;
    if (var_r1 != 0) {
        /* func_02037394 is declared void (see game_protos.h); ARM's
         * `mov r1, r0` keeps the allocator result already held in var_r1. */
        func_02037394(temp_r0, arg0, 0);
    }
    func_0202c1a8(arg0 + 0x5E0, var_r1);
}
