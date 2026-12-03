/* Converted from lsw2-cpp (func_020516f0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020516f0(ds_ptr arg0, u8 arg1, u8 arg2) {
    s32 a;
    s32 b;
    s32 c;
    s32 sp8[3];

    c      = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b      = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a      = DS_FIELD_R(s16, arg0, 0) << 0xC;
    sp8[0] = a;
    sp8[1] = b;
    sp8[2] = c;
    if (DS_FIELD_R(u8, arg0, 9) != 0) {
        func_020aa91c(func_020aaeb4(), sp8, 3, DS_FIELD_R(u8, arg0, 8), (s32) arg1, (s32) arg2);
    } else {
        func_020aa91c(func_020aaeb4(), sp8, 2, DS_FIELD_R(u8, arg0, 8), (s32) arg1, (s32) arg2);
    }
    return 0;
}
