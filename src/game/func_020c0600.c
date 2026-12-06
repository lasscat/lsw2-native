#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 unk00[0x30];
    Vec3 pos;
    u8 unk3C[9];
    u8 dirty;
    u8 unk46[6];
    s32 index;
} Obj;

static inline s32 Vec3_NotEqual(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void Vec3_Copy(const Vec3 *src, Vec3 *dst) {
    if (dst != src) {
        dst->x = src->x;
        dst->y = src->y;
        dst->z = src->z;
    }
}

static inline s32 Fx_Mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800LL) >> 12);
}

void func_020c0600(ds_ptr arg0, ds_ptr obj_va, s32 scale) {
    Obj *obj           = DS_PTR(Obj, obj_va);
    const s32 *tbl_2f8 = DS_PTR(const s32, DS_ADDR(data_0210e2f8));
    const s32 *tbl_3f8 = DS_PTR(const s32, DS_ADDR(data_0210e3f8));
    Vec3 tmp;
    int dy = Fx_Mul(tbl_3f8[obj->index], scale);
    int dx = Fx_Mul(tbl_2f8[obj->index], scale);
    s32 z  = obj->pos.z;

    (void)arg0;
    dy    = obj->pos.y + dy;
    dx    = obj->pos.x + dx;
    tmp.x = dx;
    tmp.y = dy;
    tmp.z = z;
    if (!Vec3_NotEqual(&obj->pos, &tmp)) {
        return;
    }
    Vec3_Copy(&tmp, &obj->pos);
    obj->dirty = 1;
}
