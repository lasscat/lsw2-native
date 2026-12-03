/* Converted from lsw2-cpp (func_02051b48) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} V3;
s32 func_02051b48(ds_ptr arg0, s32 arg1, s32 arg2) {
    V3 a;
    V3 b;
    s32 temp;
    s32 u;
    a.x                          = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                          = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                          = DS_FIELD_R(s16, arg0, 4) << 0xC;
    u                            = ((u16 *) arg0)[4] << 0xC;
    b.x                          = u;
    b.y                          = u;
    b.z                          = u;
    temp                         = func_02096828(DS_ADDR(data_0210930c), a, b, 2, arg1, arg2);
    DS_FIELD_W(u8, temp, 0x2C, 1);
    DS_FIELD_W(u8, temp, 0x2D, DS_FIELD_R(u8, arg0, 0xE));
    DS_FIELD_W(u8, temp, 0x1E, DS_FIELD_R(u8, arg0, 0xC));
    DS_FIELD_W(u8, temp, 0x1F, DS_FIELD_R(u8, arg0, 0xD));
    DS_FIELD_W(u8, temp, 0x2E, DS_FIELD_R(u8, arg0, 0xF));
    DS_FIELD_W(u8, temp, 0x2F, DS_FIELD_R(u8, arg0, 0x10));
    DS_FIELD_W(s16, temp, 0x30, DS_FIELD_R(s16, arg0, 0xA));
    return 0;
}
