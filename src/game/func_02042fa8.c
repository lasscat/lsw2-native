/* Converted from lsw2-cpp (func_02042fa8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;

/* Box record: centre and half-size per axis (func_0204c5fc builds centre - half / centre + half). */
typedef struct {
    s32 pad0;     /* 0x00 */
    Vec3 center;  /* 0x04 */
    s32 pad1;     /* 0x10 */
    Vec3 half;    /* 0x14 */} Bounds;

typedef struct {
    u8 pad0[0x20];
    ds_ptr bounds; /* 0x20 */
    u8 pad1[0xB0 - 0x24];
    Vec3 ref;                 /* 0xB0: point the bounds centre is measured from */} Outer;

/* Moves obj's bounds box so that its centre keeps the same offset from obj->ref but relative to
 * `point` (centre = point + (bounds->center - obj->ref)), expands it with the bounds half-size into
 * a min/max box (func_0204c5fc: {x0, x1, y0, y1, z0, z1}) and returns func_0204c8a8 on that box and
 * the value read from DS_GLOBAL(s32, data_0210930c) (+0x68, then +0x384). What that call tests or returns is not
 * established here. */
s32 func_02042fa8(ds_ptr obj_va, ds_ptr point_va) {
    Outer *obj = (obj_va != 0u) ? DS_PTR(Outer, obj_va) : NULL;
    Vec3 *point = (point_va != 0u) ? DS_PTR(Vec3, point_va) : NULL;
    ds_ptr stack_mark;
    ds_ptr box_va;
    ds_ptr center_va;
    ds_ptr bounds_va;
    ds_ptr half_va;
    Vec3 *center;
    Bounds *bounds;
    s32 ret;
    /* int (not s32) temporaries and the z, y, x per-axis order are what the compiler needs
     * for the register assignment and add operand order. */
    int x, y, z;

    stack_mark = ds_stack_mark();
    box_va = ds_stack_alloc(6u * (u32)sizeof(s32));
    center_va = ds_stack_alloc((u32)sizeof(Vec3));
    center = DS_PTR(Vec3, center_va);
    bounds_va = obj->bounds;
    bounds = DS_PTR(Bounds, bounds_va);
    half_va = (ds_ptr)((u32)bounds_va + 0x14u);
    z = bounds->center.z;
    z -= obj->ref.z;
    y = bounds->center.y;
    y -= obj->ref.y;
    x = bounds->center.x;
    x -= obj->ref.x;
    z        = point->z + z;
    y        = point->y + y;
    x        = point->x + x;
    center->x = x;
    center->y = y;
    center->z = z;
    func_0204c5fc(box_va, (s32)center_va, (s32)half_va);
    ret = func_0204c8a8(DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x384), box_va);
    ds_stack_restore(stack_mark);
    return ret;
}
