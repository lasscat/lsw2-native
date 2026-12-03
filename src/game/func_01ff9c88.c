/* Converted from lsw2-cpp (func_01ff9c88) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x; /* +0x00 */
    s32 y; /* +0x04 */
    s32 z; /* +0x08 */} Vec3;

/* Box shape layout matching func_01ff9d4c (center at +0x04, half-extent at +0x28). */
typedef struct Box {
    ds_ptr vptr; /* +0x00 (unused here) */
    Vec3 center;           /* +0x04 */
    u8 pad10[0x28 - 0x10]; /* +0x10..+0x27 (unused here) */
    Vec3 extent;           /* +0x28 */} Box;

/* Keep the bound evaluated before point->coord without altering its value. */
static inline s32 box_bound(s32 bound) {
    // FAKE: type-changing inline self-assign blocks copy propagation past point->coord
    bound = (int) bound;
    return bound;
}

/*
 * Test whether *point lies inside the inclusive axis-aligned bounding box
 * [box->center - box->extent, box->center + box->extent].
 *
 * Short-circuits left-to-right across (x <= max, x >= min, y <= max, y >= min,
 * z <= max, z >= min) and returns 1 if all six bounds hold, 0 otherwise.
 * Verified caller func_01ff9d4c passes a box shape with summed extents;
 * func_0204c508 and func_020507c0 also call this function (stubs).
 */
s32 func_01ff9c88(ds_ptr box_va, ds_ptr point_va) {
    Box *box = (box_va != 0u) ? DS_PTR(Box, box_va) : NULL;
    Vec3 *point = (point_va != 0u) ? DS_PTR(Vec3, point_va) : NULL;
    return point->x <= box_bound(box->center.x + box->extent.x) && point->x >= box_bound(box->center.x - box->extent.x) &&
           point->y <= box_bound(box->center.y + box->extent.y) && point->y >= box_bound(box->center.y - box->extent.y) &&
           point->z <= box_bound(box->center.z + box->extent.z) && point->z >= box_bound(box->center.z - box->extent.z);
}
