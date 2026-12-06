#include "ds_compat.h"
#include "game_protos.h"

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

void func_020c0708(ds_ptr self_va, ds_ptr t_va) {
    Ctl *self = DS_PTR(Ctl, self_va);
    Target *t = DS_PTR(Target, t_va);
    s32 sc    = self->scale;
    s32 z     = (s32)(((s64)t->v.z * (s64)sc + 0x800) >> 12);
    s32 y     = (s32)(((s64)t->v.y * (s64)sc + 0x800) >> 12);
    s32 x     = (s32)(((s64)t->v.x * (s64)sc + 0x800) >> 12);
    V3 v;

    v.x = x;
    v.y = y;
    v.z = z;
    if (&t->v != &v) {
        t->v.x = v.x;
        t->v.y = v.y;
        t->v.z = v.z;
    }
}
