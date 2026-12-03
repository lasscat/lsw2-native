/* Converted from lsw2-cpp (func_02052840) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

s32 func_02052840(ds_ptr arg0, s32 arg1, s32 arg2) {
    V3 f;
    V3 c;
    s32 temp;

    f.x                          = DS_FIELD_R(s16, arg0, 0) << 0xC;
    f.y                          = DS_FIELD_R(s16, arg0, 2) << 0xC;
    f.z                          = DS_FIELD_R(s16, arg0, 4) << 0xC;
    c.x                          = 0x19000;
    c.y                          = 0x19000;
    c.z                          = 0x19000;
    temp                         = (s32) func_02096828(DS_ADDR(data_0210930c), f, c, 0xB, arg1, arg2);
    DS_FIELD_W(s32, temp, 0x2C, (s32) DS_FIELD_R(u8, arg0, 8));
    return 0;
}
