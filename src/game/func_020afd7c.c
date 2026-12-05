/* Converted from lsw2-cpp (func_020afd7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020afd7c(s32 arg0, s32 arg1) {
    func_020afcac(2);
    /* ARM line 13-14: mov r0, r4 (arg1); bl MB_StartParentFromIdle.
     * This is a plain direct bl. The frozen ARM tests r0 immediately after
     * the call; r0 was loaded with arg1 at line 13. */
    MB_StartParentFromIdle(arg1);
    if (arg1 != 0) {
        func_020afcac(7);
        return;
    }
    if (func_020af8bc(arg0) != 0) {
        return;
    }
    OS_Terminate();
}
