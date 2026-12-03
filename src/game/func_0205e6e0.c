/* Converted from lsw2-cpp (func_0205e6e0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205e6e0(s32 arg0, s32 arg1, s32 arg2) {
    if (!(arg0 & 3) && !(arg1 & 3) && !(arg2 & 3)) {
        func_020cf27c(arg1, arg0);
    } else {
        MI_CpuCopy8(arg1, arg0);
    }
    return arg0;
}
