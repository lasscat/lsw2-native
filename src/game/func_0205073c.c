/* Converted from lsw2-cpp (func_0205073c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

void func_0205073c(ds_ptr arg0, ds_ptr arg1) {
    s32 *p = DS_PTR(s32, arg0);
    s32 *q = DS_PTR(s32, arg1);
    s32 t;

    q[0] = (p[1] - p[0xA]) - p[0xC];
    t    = p[1] + p[0xA];
    q[1] = t + p[0xC];
    q[2] = p[2] - p[0xB];
    q[3] = p[2] + p[0xB];
    q[4] = (p[3] - p[0xC]) - p[0xA];
    t    = p[3] + p[0xC];
    q[5] = t + p[0xA];
}
