/* Converted from lsw2-cpp (func_02051a6c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef ds_vec3 V3;
s32 func_02051a6c(ds_ptr arg0, s32 arg1, s32 arg2) {
    V3 a;
    V3 b;
    s32 temp;
    a.x                          = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                          = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                          = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b.x                          = (s32)DS_PTR(u16, arg0)[4] << 0xC;
    b.y                          = (s32)DS_PTR(u16, arg0)[5] << 0xC;
    b.z                          = (s32)DS_PTR(u16, arg0)[6] << 0xC;
    temp                         = func_02096828(DS_ADDR(data_0210930c), a, b, 2, (u8)arg1, (u8)arg2);
    DS_FIELD_W(s8, temp, 0x2C, 0);
    DS_FIELD_W(u8, temp, 0x2D, DS_FIELD_R(u8, arg0, 0x12));
    DS_FIELD_W(u8, temp, 0x1E, DS_FIELD_R(u8, arg0, 0x10));
    DS_FIELD_W(u8, temp, 0x1F, DS_FIELD_R(u8, arg0, 0x11));
    DS_FIELD_W(u8, temp, 0x2E, DS_FIELD_R(u8, arg0, 0x13));
    DS_FIELD_W(u8, temp, 0x2F, DS_FIELD_R(u8, arg0, 0x14));
    DS_FIELD_W(s16, temp, 0x30, DS_FIELD_R(s16, arg0, 0xE));
    return 0;
}
