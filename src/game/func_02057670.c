/* Converted from lsw2-cpp (func_02057670) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct Big {
    u8 unk[0x250];
    Vec3 pos;
} Big;

void func_02057670(s32 arg0, ds_ptr arg1_va) {
    Vec3s *arg1 = (arg1_va != 0u) ? DS_PTR(Vec3s, arg1_va) : NULL;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr t_va = ds_stack_alloc(12u);
    Vec3 *t = DS_PTR(Vec3, t_va);
    ds_ptr g_va;
    Big *g;
    s16 vy;
    s32 x;
    s32 y;
    s32 z;

    DS_UNUSED(arg0);
    z   = (s32)((u32)(s32)arg1->z << 12);
    x   = (s32)((u32)(s32)arg1->x << 12);
    vy  = arg1->y;
    y   = (s32)((u32)(s32)vy << 12);
    t->x = x;
    t->y = y;
    t->z = z;

    g_va = game_camera_get();
    if (g_va + 0x250u == t_va) {
        ds_stack_restore(sp_mark);
        return;
    }
    g = DS_PTR(Big, g_va);
    g->pos.x = t->x;
    g->pos.y = t->y;
    g->pos.z = t->z;
    ds_stack_restore(sp_mark);
}
