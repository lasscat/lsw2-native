/* Converted from lsw2-cpp (func_0204d638) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 pad0;
    s32 x;
    s32 y;
    s32 z;
    u8 pad10[0x18];
    s32 halfHeight;
    s32 radius;} Shape;

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Point;

static inline s32 FxMul(s32 x, s32 y) {
    return (s32) (((s64) x * y + 0x800) >> 12);
}

/* Point-in-cylinder test: vertical extent first, then XZ distance vs. radius. */
s32 func_0204d638(ds_ptr a_va, ds_ptr p_va) {
    Shape *a = (a_va != 0u) ? DS_PTR(Shape, a_va) : NULL;
    Point *p = (p_va != 0u) ? DS_PTR(Point, p_va) : NULL;
    s32 h    = a->halfHeight;
    s32 aMax = a->y;
    s32 aMin = aMax;
    s32 dx;
    s32 dz;
    s32 rr;

    aMax += h;
    aMin -= h;
    if (aMax < p->y) {
        return 0;
    }
    if (aMin > p->y) {
        return 0;
    }

    dx = p->x;
    rr = a->radius;
    dz = p->z;
    dx -= a->x;
    dz -= a->z;
    dx = FxMul(dx, dx);
    dz = FxMul(dz, dz);
    rr = FxMul(rr, rr);
    if (dx + dz <= rr) {
        return 1;
    }
    return 0;
}
