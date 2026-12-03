/* Converted from lsw2-cpp (func_020af42c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_020af42c(s32 arg0) {
    DC_FlushRange(arg0 + 0x40, 0x200);
    MI_CpuCopy8(arg0 + 0x640, arg0 + 0x40, 0x70);
    DC_FlushRange(arg0 + 0x40, 0x70);
}
