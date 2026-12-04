/* Converted from lsw2-cpp (func_0205178c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_0205178c(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 a;
    ds_vec3 b;
    ds_ptr temp;

    a.x                         = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                         = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                         = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b.x                         = DS_FIELD_R(u16, arg0, 8) << 0xC;
    b.y                         = DS_FIELD_R(u16, arg0, 10) << 0xC;
    b.z                         = DS_FIELD_R(u16, arg0, 12) << 0xC;
    temp                        = func_02096828(DS_ADDR(data_0210930c), a, b, 8, (u8)arg1, (u8)arg2);
    DS_FIELD_W(u8, temp, 0x3B, DS_FIELD_R(u8, arg0, 0xE));
    return 0;
}
