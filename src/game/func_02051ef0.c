/* Converted from lsw2-cpp (func_02051ef0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} V3;
s32 func_02051ef0(ds_ptr arg0, s32 arg1, s32 arg2) {
    V3 a;
    V3 b;
    V3 v;
    void *temp;
    s32 u;
    s32 w;
    a.x                         = DS_FIELD_R(s16, arg0, 0) << 0xC;
    a.y                         = DS_FIELD_R(s16, arg0, 2) << 0xC;
    a.z                         = DS_FIELD_R(s16, arg0, 4) << 0xC;
    u                           = ((u16 *) arg0)[4] << 0xC;
    w                           = ((u16 *) arg0)[5] << 0xC;
    b.x                         = u;
    b.y                         = w;
    b.z                         = u;
    temp                        = (void *) func_02096828(DS_ADDR(data_0210930c), a, b, 3, arg1, arg2);
    DS_FIELD_W(u8, temp, 0x2C, 2);
    DS_FIELD_W(u8, temp, 0x2D, DS_FIELD_R(u8, arg0, 0x14));
    DS_FIELD_W(u8, temp, 0x1E, DS_FIELD_R(u8, arg0, 0x12));
    DS_FIELD_W(u8, temp, 0x1F, DS_FIELD_R(u8, arg0, 0x13));
    {
        s32 vx;
        s32 vy;
        s32 vz;
        vx  = DS_FIELD_R(s16, arg0, 0xC) << 0xC;
        vz  = DS_FIELD_R(s16, arg0, 0x10) << 0xC;
        vy  = DS_FIELD_R(s16, arg0, 0xE) << 0xC;
        v.x = vx;
        v.y = vy;
        v.z = vz;
    }
    {
        s32 *src = (s32 *) &v;
        if ((s32 *) ((u8 *) temp + 0x30) != src) {
            DS_FIELD_W(s32, temp, 0x30, DS_FIELD_R(s32, src, 0));
            DS_FIELD_W(s32, temp, 0x34, DS_FIELD_R(s32, src, 4));
            DS_FIELD_W(s32, temp, 0x38, DS_FIELD_R(s32, src, 8));
        }
    }
    return 0;
}
