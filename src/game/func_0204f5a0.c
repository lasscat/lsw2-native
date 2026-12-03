/* Converted from lsw2-cpp (func_0204f5a0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* func_0204f5a0: normalises the vector passed by value (x, y, z) and writes the
 * result to out[0..2].  The zero vector is detected first; in that case the
 * global zero vector DS_GLOBAL(Vec3, data_020ff9b4) is copied instead.
 * The three components are tested through volatile loads, so the components are
 * read again (not reused from the test) in the normalising branch.
 */

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

void func_0204f5a0(ds_ptr out_va, s32 a, ds_vec3 v) {
    Vec3 *out = (out_va != 0u) ? DS_PTR(Vec3, out_va) : NULL;
    s64 t;
    s64 div;
    s32 sqrt;

    if (*(volatile s32 *) &v.x == 0 && *(volatile s32 *) &v.y == 0 && *(volatile s32 *) &v.z == 0) {
        if (&v != DS_ADDR(data_020ff9b4)) {
            v.x = DS_GLOBAL(Vec3, data_020ff9b4).x;
            v.y = DS_GLOBAL(Vec3, data_020ff9b4).y;
            v.z = DS_GLOBAL(Vec3, data_020ff9b4).z;
        }
    } else {
        t = (s64) v.x * v.x;
        t += (s64) v.y * v.y;
        t += (s64) v.z * v.z;

        DS_MMIO_W16(0x04000280u, 2);
        DS_MMIO_W64(0x04000290u, 1LL << 56);
        DS_MMIO_W64(0x04000298u, t);
        DS_MMIO_W16(0x040002B0u, 1);
        DS_MMIO_W64(0x040002B8u, t << 2);

        while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
        }
        sqrt = (s32) DS_MMIO_R32(0x040002B4u);

        while (DS_MMIO_R16(0x04000280u) & 0x8000) {
        }
        div = (s64) DS_MMIO_R64(0x040002A0u);
        div *= sqrt;

        v.x = (s32) ((div * v.x + (1LL << 44)) >> 45);
        v.y = (s32) ((div * v.y + (1LL << 44)) >> 45);
        v.z = (s32) ((div * v.z + (1LL << 44)) >> 45);
    }

    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
}
