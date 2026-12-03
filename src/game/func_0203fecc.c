/* Converted from lsw2-cpp (func_0203fecc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

ds_ptr func_0203fecc(ds_ptr arg0) {
    void *result;
    void *node;
    void *ent;
    s32 best_dist;

    node      = DS_FIELD_R(ds_ptr, DS_ADDR(data_021019f4) + DS_GLOBAL(s32, data_027e02a4) * 0x38, 4);
    result    = NULL;
    best_dist = 0x7fffffff;

    while (node != NULL) {
        ent = DS_FIELD_R(ds_ptr, node, 0);
        if (DS_FIELD_R(u16, ent, 0xc) == 4 && DS_FIELD_R(u16, ent, 0x212) == 0x136) {
            s32 dx = DS_FIELD_R(s32, ent, 0xb0) - arg0->x;
            s32 dy = DS_FIELD_R(s32, ent, 0xb4) - arg0->y;
            s32 dz = DS_FIELD_R(s32, ent, 0xb8) - arg0->z;
            s64 t  = (s64) dz * dz;
            s32 dist;
            t += (s64) dx * dx + (s64) dy * dy;

            DS_MMIO_W16(0x040002b0u, 1);
            DS_MMIO_W64(0x040002b8u, t << 2);
            while (DS_MMIO_R16(0x040002b0u) & 0x8000) {
            }
            dist = ((s32) DS_MMIO_R32(0x040002b4u) + 1) >> 1;
            if (dist < best_dist) {
                result    = ent;
                best_dist = dist;
            }
        }
        node = DS_FIELD_R(ds_ptr, node, 4);
    }
    return result;
}
