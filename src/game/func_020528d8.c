/* Converted from lsw2-cpp (func_020528d8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;
typedef struct {
    u8 d[0x48];} Tpl;
typedef struct {
    u8 pad[8];
    u32 flags;} Obj;

ds_ptr func_020528d8(ds_ptr arg0) {
    u16 p[3];
    Vec pos;
    s32 v[3];
    Tpl t;
    Obj *obj;
    s32 ok   = 0;
    u32 kind = DS_FIELD_R(u8, arg0, 0xC);
    s32 vz;
    s32 vy;
    s32 vx;
    u16 w;
    if (kind == 100) {
        if (func_0208c7e8(DS_ADDR(data_02104dc4)) != 0) {
            ok = 1;
        }
    } else {
        if (func_02086534(DS_ADDR(data_02104d90), kind) != 0) {
            ok = 1;
        }
    }
    if (!ok) {
        return 0;
    }
    vz    = DS_FIELD_R(s16, arg0, 4) << 12;
    vy    = DS_FIELD_R(s16, arg0, 2) << 12;
    vx    = DS_FIELD_R(s16, arg0, 0) << 12;
    pos.x = vx;
    pos.y = vy;
    pos.z = vz;
    w     = (u16) ((DS_FIELD_R(u16, arg0, 0xA) << 16) / 360);
    p[0]  = 0;
    p[1]  = w;
    p[2]  = 0;
    v[0]  = 0x1000;
    v[1]  = 0x1000;
    v[2]  = 0x1000;
    func_020accac(&t, &pos, p, v);
    obj = (Obj *) func_02015138(DS_FIELD_R(u16, arg0, 8), 0, &t);
    obj->flags &= 0xfffdfedf;
    return obj;
}
