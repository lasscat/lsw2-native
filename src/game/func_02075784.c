/* Converted from lsw2-cpp (func_02075784) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

u32 func_02075784(ds_ptr arg0, u32 arg1, u32 arg2) {
    u32 n = DS_FIELD_R(u32, arg0, 8);
    u32 a;
    u32 b;

    if (arg1 > 0x3fffffff - n) {
        func_02075b1c();
    }
    if (n < 0x15555555) {
        a = (3 * (n + 1)) / 5;
        return n + *((arg1 > a) ? &arg1 : &a);
    } else if (n < 0x2aaaaaaa) {
        b = (n + 1) / 2;
        return n + *((arg1 > b) ? &arg1 : &b);
    }
    return 0x3fffffff;
}
