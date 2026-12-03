/* Converted from lsw2-cpp (func_0205e778) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205e778(s32 arg0, s32 arg1, s32 arg2) {
    s32 t = arg2 - arg1;
    s32 p = NNS_FndCreateExpHeapEx(arg1, t, 2);
    func_020c2b6c((void *) DS_ADDR(data_0210284c)[arg0 * 8], p, 4);
    NNS_FndSetAllocModeForExpHeap(p, 1);
    DS_ADDR(data_02102848)[arg0 * 8] = p;
    DS_ADDR(data_0210285c)[arg0 * 8] = arg1;
    DS_ADDR(data_02102860)[arg0 * 8] = arg2;
    DS_ADDR(data_02102864)[arg0 * 8] = t;
    DS_GLOBAL(s32, data_02102844) += 1;
}
