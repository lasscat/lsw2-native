/* Converted from lsw2-cpp (func_0203ffbc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec;

typedef struct {
    u8 pre[0x24];
    Vec pos;
    s32 s[3];
    u16 w[4];
    u8 f[2];} Tpl;

void func_0203ffbc(ds_ptr arg0) {
    s32 q[2];
    u16 p[4];
    s32 v[3];
    Tpl t;
    void *obj;

    q[0] = DS_FIELD_R(s32, DS_ADDR(data_020ed2b4), 8);
    q[1] = DS_FIELD_R(s32, DS_ADDR(data_020ed2b4), 0xC);
    v[0] = 0x1000;
    v[1] = 0x1000;
    v[2] = 0x1000;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    func_020accac(&t, arg0, p, v);
    obj                         = func_02015138(q[func_02062ae4(1)], 0, &t);
    DS_FIELD_W(s32, obj, 0x84, 0x17);
}
