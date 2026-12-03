/* Converted from lsw2-cpp (func_02057670) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;} Vec3s;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 unk[0x250];
    Vec3 pos;} Big;

void func_02057670(s32 arg0, ds_ptr arg1_va) {
    Vec3s *arg1 = (arg1_va != 0u) ? DS_PTR(Vec3s, arg1_va) : NULL;
    Big *g;
    Vec3 *src;
    s16 vy;
    s32 x, y, z;
    Vec3 t;

    src = &t;
    vy  = arg1->y;
    z   = arg1->z << 12;
    x   = arg1->x << 12;
    y   = vy << 12;
    t.x = x;
    t.y = y;
    t.z = z;

    g = func_020aaeb4(x, y, vy, z);
    if (&g->pos == src) {
        return;
    }
    g->pos.x = src->x;
    g->pos.y = src->y;
    g->pos.z = src->z;
}
