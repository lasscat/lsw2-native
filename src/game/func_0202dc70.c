/* Converted from lsw2-cpp (func_0202dc70) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

ds_ptr func_0202dc70(s32 arg0, s32 arg1, s32 arg2) {
    u16 var_r4 = 0u;
    s32 var_r3;
    ds_ptr ptr;

    switch (arg1) {
        case 1:
            var_r4 = (u16) func_02062a7c(0xC8, 0x12C);
            break;
        case 2:
            var_r4 = (u16) func_02062a7c(0xA, 0x3C);
            break;
    }

    ptr = func_0205e80c(0x20, 1, 4);
    if (ptr == 0u) {
        return 0u;
    }
    if (arg1 != 1) {
        arg2 = 0;
    }
    var_r3 = (arg2 != 0) ? 1 : 0;
    return func_020327ec(ptr, arg0, (s16) var_r4, (s8) var_r3);
}
