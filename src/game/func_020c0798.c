#include "ds_compat.h"
#include "game_protos.h"

enum {
    FX_ONE   = 0x1000,
    FX_HALF  = 0x800,
    FX_SHIFT = 12
};

typedef struct {
    s32 x, y, z;
} V3;

typedef struct {
    u8 pad[0x60];
    V3 v;
} Target;

typedef struct {
    u8 pad[0x14];
    s32 scale;
} Ctl;

void func_020c0798(ds_ptr self_va, ds_ptr t_va, s32 a0) {
    Ctl *self = DS_PTR(Ctl, self_va);
    Target *t = DS_PTR(Target, t_va);
    s32 x, y, z;
    s32 dz, dy, dx;
    s32 one_minus_scale;
    V3 v;

    one_minus_scale = FX_ONE - self->scale;
    x               = t->v.x;
    y               = t->v.y;
    z               = t->v.z;
    dz              = (s32)(((s64)z * (s64)one_minus_scale + FX_HALF) >> FX_SHIFT);
    dy              = (s32)(((s64)y * (s64)one_minus_scale + FX_HALF) >> FX_SHIFT);
    dx              = (s32)(((s64)x * (s64)one_minus_scale + FX_HALF) >> FX_SHIFT);
    dz              = (s32)(((s64)dz * (s64)a0 + FX_HALF) >> FX_SHIFT);
    dy              = (s32)(((s64)dy * (s64)a0 + FX_HALF) >> FX_SHIFT);
    dx              = (s32)(((s64)dx * (s64)a0 + FX_HALF) >> FX_SHIFT);
    v.x             = x - dx;
    v.y             = y - dy;
    v.z             = z - dz;
    if (&t->v != &v) {
        t->v.x = v.x;
        t->v.y = v.y;
        t->v.z = v.z;
    }
}
