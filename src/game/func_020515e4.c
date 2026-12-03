/* Converted from lsw2-cpp (func_020515e4) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u8 d[0x48];} Mtx;

ds_ptr func_020515e4(ds_ptr arg0, ds_ptr arg1, ds_ptr arg2) {
    u16 rot[3];
    Vec pos;
    Vec scale;
    Mtx m;
    void *obj;
    u16 type;
    s32 pz;
    s32 py;
    s32 px;
    u16 w;
    s32 sz;
    s32 sy;
    s32 sx;
    type = DS_ADDR(data_020ed688)[DS_FIELD_R(u16, arg0, 8)];
    if (type >= 444) {
        return 0;
    }
    pz      = DS_FIELD_R(s16, arg0, 4) << 12;
    py      = DS_FIELD_R(s16, arg0, 2) << 12;
    px      = DS_FIELD_R(s16, arg0, 0) << 12;
    pos.x   = px;
    pos.y   = py;
    pos.z   = pz;
    w       = (u16) ((DS_FIELD_R(s16, arg0, 0xC) << 16) / 360);
    rot[0]  = 0;
    rot[1]  = w;
    rot[2]  = 0;
    sz      = DS_FIELD_R(s16, arg0, 0x14) << 12;
    sy      = DS_FIELD_R(s16, arg0, 0x12) << 12;
    sx      = DS_FIELD_R(s16, arg0, 0x10) << 12;
    scale.x = sx;
    scale.y = sy;
    scale.z = sz;
    func_020accac(&m, &pos, rot, &scale);
    obj = func_02015138(type, 0, &m);
    func_0208fec8(DS_FIELD_R(s32, DS_ADDR(data_0210930c), 0x68), obj);
    func_02083cd8(DS_ADDR(data_021098d0), obj, arg1, arg2);
    return obj;
}
