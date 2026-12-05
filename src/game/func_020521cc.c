/* Converted from lsw2-cpp (func_020521cc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

s32 func_020521cc(ds_ptr arg0, s32 arg1, s32 arg2) {
    ds_vec3 a;
    ds_vec3 b;
    s32 temp;
    u16 tmp;
    volatile u16 rot[2]; // FAKE: local volatile keeps the dead rot[] spill (store/reload/store at sp+0x1a/0x18)

    a.x                          = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                          = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                          = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b.x                          = DS_FIELD_R(u16, arg0, 0x08) << 0xC;
    b.y                          = DS_FIELD_R(u16, arg0, 0x0A) << 0xC;
    b.z                          = DS_FIELD_R(u16, arg0, 0x08) << 0xC;
    temp                         = func_02096828(DS_ADDR(data_0210930c), a, b, 4, arg1, arg2);
    DS_FIELD_W(u8, temp, 0x2C, 2);
    DS_FIELD_W(u8, temp, 0x2D, DS_FIELD_R(u8, arg0, 0x10));
    DS_FIELD_W(u8, temp, 0x1E, DS_FIELD_R(u8, arg0, 0xE));
    DS_FIELD_W(u8, temp, 0x1F, DS_FIELD_R(u8, arg0, 0xF));
    rot[1]                       = (DS_FIELD_R(s16, arg0, 0xC) << 16) / 360;
    tmp                          = rot[1];
    DS_FIELD_W(u16, temp, 0x2E, tmp);
    rot[0]                       = tmp;
    return 0;
}
