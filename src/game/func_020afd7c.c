/* Converted from lsw2-cpp (func_020afd7c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020afd7c(s32 arg0, s32 arg1) {
    func_020afcac(2);
    /* 0x020AFD98 tests the SDK result in r0. */
    if (MB_StartParentFromIdle(arg1) != 0) {
        func_020afcac(7);
        return;
    }
    if (func_020af8bc(arg0) != 0) {
        return;
    }
    OS_Terminate();
}
