/* Converted from lsw2-cpp (func_0209bd08) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0209bd08(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp0[24];

    ds_memset(sp0, 0, arg3 + 1);
    func_02066b4c(arg2, arg3, (arg1 * 0x18) + (arg0 + 0x51));
}
