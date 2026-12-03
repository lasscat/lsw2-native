/* Converted from lsw2-cpp (func_0202928c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    u8 pad[0xb0];
    Vec3 pos;} Obj;

void func_0202928c(ds_ptr out_va, ds_ptr obj_va, ds_ptr p_va) {
    s32 *out = (out_va != 0u) ? DS_PTR(s32, out_va) : NULL;
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Vec3 *p = (p_va != 0u) ? DS_PTR(Vec3, p_va) : NULL;
    s64 t;
    s32 dx, dy, dz;

    if (obj == 0) {
        *out = 0;
        *out -= 0x80000001;
        return;
    }
    dx = obj->pos.x - p->x;
    dy = obj->pos.y - p->y;
    dz = obj->pos.z - p->z;
    t  = (s64) dz * dz;
    t += (s64) dx * dx + (s64) dy * dy;
    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);
    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    *out = ((s32) DS_MMIO_R32(0x040002B4u) + 1) >> 1;
}
