#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Obj {
    u8 pad0[0x30];
    Vec3 pos;
    u8 pad3c[0x45 - 0x3c];
    u8 dirty;
    u8 pad46[0x4c - 0x46];
    s32 index;
} Obj;

static inline int Vec3_equal_v(const Vec3 *a, s32 x, s32 y, s32 z) {
    return a->x == x && a->y == y && a->z == z;
}

static inline void Vec3_assign_v(Vec3 *dst, const Vec3 *src, s32 x) {
    if (dst != src) {
        dst->x = x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

s32 func_020c055c(ds_ptr unused, ds_ptr obj_va) {
    Obj *obj           = DS_PTR(Obj, obj_va);
    const s32 *tbl_2f8 = DS_PTR(const s32, DS_ADDR(data_0210e2f8));
    const s32 *tbl_3f8 = DS_PTR(const s32, DS_ADDR(data_0210e3f8));
    Vec3 v;
    int changed;
    s32 z;
    s32 y;
    s32 x;

    (void)unused;
    z       = obj->pos.z;
    y       = obj->pos.y + tbl_3f8[obj->index];
    x       = obj->pos.x + tbl_2f8[obj->index];
    v.x     = x;
    v.y     = y;
    v.z     = z;
    changed = !Vec3_equal_v(&obj->pos, x, y, z);
    if (!changed) {
        return changed;
    }
    Vec3_assign_v(&obj->pos, &v, x);
    obj->dirty = 1;
    return 1;
}
