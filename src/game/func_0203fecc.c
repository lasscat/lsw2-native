/* Converted from lsw2-cpp (func_0203fecc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

ds_ptr func_0203fecc(ds_ptr arg0) {
    ds_ptr result;
    ds_ptr node;
    ds_ptr ent;
    s32 best_dist;

    /* ARM 0x0008..0x0024: node = [data_021019f4 + slot*0x38 + 4],
     * best = 0 - 0x80000001 = 0x7fffffff, r1 = 0. */
    node      = DS_FIELD_R(ds_ptr,
                           (u32)DS_ADDR(data_021019f4) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u,
                           4);
    result    = 0u;
    best_dist = 0x7fffffff;

    while (node != 0u) {
        ent = DS_FIELD_R(ds_ptr, node, 0);
        if (DS_FIELD_R(u16, ent, 0xc) == 4 &&
            DS_FIELD_R(u16, ent, 0x212) == 0x136) {
            Vec3 *v = DS_PTR(Vec3, arg0);
            s32 dx = DS_FIELD_R(s32, ent, 0xb0) - v->x;
            s32 dy = DS_FIELD_R(s32, ent, 0xb4) - v->y;
            s32 dz = DS_FIELD_R(s32, ent, 0xb8) - v->z;
            s64 t  = (s64) dz * dz;
            s32 dist;
            t += (s64) dx * dx + (s64) dy * dy;

            /* ARM 0x0044 strh [r5]=W16(SQRTCNT,1);
             * 0x0048 str [r5,#8]=W32(PARAM low), 0x0050 str [r5,#12]=W32(high)
             * (adjacent words of aligned 64-bit SQRT_PARAM);
             * 0x0054 ldrh [r5] R16 busy poll; 0x005c ldr [0x040002b4] R32. */
            DS_MMIO_W16(DS_REG_SQRTCNT, 1);
            DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)t << 2);
            while (DS_MMIO_R16(DS_REG_SQRTCNT) & 0x8000u) {
            }
            dist = ((s32) DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1) >> 1;
            if (dist < best_dist) {
                result    = ent;
                best_dist = dist;
            }
        }
        node = DS_FIELD_R(ds_ptr, node, 4);
    }
    return result;
}
