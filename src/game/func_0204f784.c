/* Converted from lsw2-cpp (func_0204f784) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    int z;} Vec3;

typedef struct {
    s32 d;
    Vec3 n;} Plane;

static inline s32 FX_MUL(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

void func_0204f784(ds_ptr out_va, ds_ptr p_va, ds_ptr pl_va) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    Vec3 *p = (p_va != 0u) ? DS_PTR(Vec3, p_va) : NULL;
    Plane *pl = (pl_va != 0u) ? DS_PTR(Plane, pl_va) : NULL;
    s32 x  = p->x;
    s32 nz = pl->n.z;
    s32 t;
    s32 nx = pl->n.x;
    s32 ny = pl->n.y;
    int z;
    ny   = -ny;
    z    = FX_MUL(nz, p->z);
    t    = FX_MUL(nx, x);
    nz   = t + z;
    z    = nz + pl->d;
    *out = FX_Div(z, ny);
}
