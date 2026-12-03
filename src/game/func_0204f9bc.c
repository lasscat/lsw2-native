/* Converted from lsw2-cpp (func_0204f9bc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_0204f9bc(ds_ptr out, ds_ptr a1, ds_ptr a2_va, ds_ptr a3_va, s32 a4) {
    Vec3 *a2 = (a2_va != 0u) ? DS_PTR(Vec3, a2_va) : NULL;
    Vec3 *a3 = (a3_va != 0u) ? DS_PTR(Vec3, a3_va) : NULL;
    Vec3 d;
    s32 dz = a3->z - a2->z;
    s32 dx = a3->x - a2->x;
    s32 dy = a3->y - a2->y;
    d.x    = dx;
    d.y    = dy;
    d.z    = dz;
    func_01ff97c4(out, a1, a2, &d, a4);
}
