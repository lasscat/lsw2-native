/* Converted from lsw2-cpp (func_02051ff4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} V3;

s32 func_02051ff4(ds_ptr arg0, s32 arg1, s32 arg2) {
    V3 a;
    V3 b;
    void *temp;
    volatile u16 tmp[2];
    u16 w;
    s32 x;

    a.x                          = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                          = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                          = DS_FIELD_R(s16, arg0, 4) << 0xC;
    b.x                          = ((u16 *) arg0)[4] << 0xC;
    b.y                          = ((u16 *) arg0)[5] << 0xC;
    b.z                          = ((u16 *) arg0)[6] << 0xC;
    temp                         = (void *) func_02096828(DS_ADDR(data_0210930c), a, b, 4, arg1, arg2);
    DS_FIELD_W(u8, temp, 0x2C, 0);
    DS_FIELD_W(u8, temp, 0x2D, DS_FIELD_R(u8, arg0, 0x12));
    DS_FIELD_W(u8, temp, 0x1E, DS_FIELD_R(u8, arg0, 0x10));
    DS_FIELD_W(u8, temp, 0x1F, DS_FIELD_R(u8, arg0, 0x11));
    x                            = DS_FIELD_R(s16, arg0, 0xE) << 16;
    tmp[1]                       = (u16) (x / 360);
    w                            = tmp[1];
    tmp[0]                       = w;
    DS_FIELD_W(u16, temp, 0x2E, w);
    return 0;
}
