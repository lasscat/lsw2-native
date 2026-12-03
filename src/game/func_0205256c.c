/* Converted from lsw2-cpp (func_0205256c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205256c(ds_ptr arg0) {
    s32 sp14[3];
    s32 sp8[3];
    s32 a;
    s32 b;
    s32 c;
    s32 temp_r0;

    a       = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b       = DS_FIELD_R(s16, arg0, 2) << 0xC;
    c       = DS_FIELD_R(s16, arg0, 0) << 0xC;
    sp14[0] = c;
    sp14[1] = b;
    sp14[2] = a;
    sp8[0]  = DS_FIELD_R(u16, arg0, 8) << 0xC;
    sp8[1]  = 0;
    sp8[2]  = 0;
    temp_r0 = func_0205e80c(0x20, 3, 4);
    if (temp_r0 != 0) {
        func_02063d0c(temp_r0, sp14, sp8, 0, (s32) DS_FIELD_R(u8, arg0, 0xA),
                      (s32) DS_FIELD_R(u8, arg0, 0xB));
    }
    return 0;
}
