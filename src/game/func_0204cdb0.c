/* Converted from lsw2-cpp (func_0204cdb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;} Vec3;

/* ShapeData vtable layout: slot 0 at byte offset 0. All addresses are ds_ptr. */
typedef struct ShapeData {
    ds_ptr vtbl;        /* 0x00 */
    Vec3 pos;           /* 0x04 */
    s32 f10, f14, f18, f1c, f20; /* 0x10..0x24 */
    s8 f24;             /* 0x24 */
    s8 type;            /* 0x25 */
    s8 f26;             /* 0x26 */
} ShapeData;

/* SphereData = ShapeData base + radius at 0x28. */
typedef struct SphereData {
    ds_ptr vtbl;        /* 0x00 */
    Vec3 pos;           /* 0x04 */
    s32 f10, f14, f18, f1c, f20; /* 0x10..0x24 */
    s8 f24;             /* 0x24 */
    s8 type;            /* 0x25 */
    s8 f26;             /* 0x26 */
    s32 radius;         /* 0x28 */
} SphereData;

typedef struct Capsule {
    ds_ptr vtable;
    Vec3 pos;
    s32 pad[6];
    s32 halfHeight;
    s32 radius;} Capsule;

/* Shape vtable slot 0: ds_vec3 fn(ds_ptr, ds_ptr). Named typedef keeps the
 * function-pointer type out of the DS_VCALL argument list. */
typedef ds_vec3 (*FnSlot0)(ds_ptr, ds_ptr);

/* Slot 0 of the vtable at data_020fe454 builds a local sphere at the end of
 * the axis picked by the sign of other[1] (pos.y +/- halfHeight) and forwards
 * through its vtable DS_ADDR(data_020fe454), whose slot 0 is func_0204cf4c.
 * Constructors are lowered to explicit field stores; each local object lives
 * in the DS scratch arena so its ds_ptr can be passed to DS_VCALL. */
ds_vec3 func_0204cdb0(ds_ptr capsule_va, ds_ptr other) {
    Capsule *capsule = (capsule_va != 0u) ? DS_PTR(Capsule, capsule_va) : NULL;
    s32 sign = DS_FIELD_R(s32, other, 4);

    if (sign > 0) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr shape = ds_stack_alloc((u32) sizeof(SphereData));
        /* FAKE: volatile local forces the target's never-read store of radius. */
        volatile s32 r = capsule->radius;
        Vec3 center;
        s32 y = capsule->pos.y;
        ds_vec3 out;

        DS_UNUSED(r);
        y += capsule->halfHeight;
        center.x = capsule->pos.x;
        center.y = y;
        center.z = capsule->pos.z;

        /* ShapeData ctor stores, in ARM order: vtable, pos, f10..f20, then call. */
        DS_FIELD_W(ds_ptr, shape, 0x00u, DS_ADDR(data_020fcd18));
        DS_FIELD_W(s32, shape, 0x04u, center.x);
        DS_FIELD_W(s32, shape, 0x08u, center.y);
        DS_FIELD_W(s32, shape, 0x0Cu, center.z);
        DS_FIELD_W(s32, shape, 0x10u, 0);
        DS_FIELD_W(s32, shape, 0x14u, 0);
        DS_FIELD_W(s32, shape, 0x18u, 0);
        DS_FIELD_W(s32, shape, 0x1Cu, 0);
        DS_FIELD_W(s32, shape, 0x20u, 0);
        func_0200af88(shape + 0x24u, -1);
        DS_FIELD_W(s8, shape, 0x25u, -1);
        DS_FIELD_W(s8, shape, 0x26u, 0);

        /* SphereData ctor overrides vtable/type and loads radius from data. */
        DS_FIELD_W(ds_ptr, shape, 0x00u, DS_ADDR(data_020fe454));
        DS_FIELD_W(s8, shape, 0x25u, 1);
        DS_FIELD_W(s32, shape, 0x28u, DS_GLOBAL(s32, data_020ff9a8));

        out = DS_VCALL(shape, 0x00u, FnSlot0, shape, other);
        ds_stack_restore(mark);
        return out;
    } else {
        ds_ptr mark = ds_stack_mark();
        ds_ptr shape = ds_stack_alloc((u32) sizeof(SphereData));
        /* FAKE: volatile local forces the target's never-read store of radius. */
        volatile s32 r = capsule->radius;
        Vec3 center;
        s32 y = capsule->pos.y;
        ds_vec3 out;

        DS_UNUSED(r);
        y -= capsule->halfHeight;
        center.x = capsule->pos.x;
        center.y = y;
        center.z = capsule->pos.z;

        DS_FIELD_W(ds_ptr, shape, 0x00u, DS_ADDR(data_020fcd18));
        DS_FIELD_W(s32, shape, 0x04u, center.x);
        DS_FIELD_W(s32, shape, 0x08u, center.y);
        DS_FIELD_W(s32, shape, 0x0Cu, center.z);
        DS_FIELD_W(s32, shape, 0x10u, 0);
        DS_FIELD_W(s32, shape, 0x14u, 0);
        DS_FIELD_W(s32, shape, 0x18u, 0);
        DS_FIELD_W(s32, shape, 0x1Cu, 0);
        DS_FIELD_W(s32, shape, 0x20u, 0);
        func_0200af88(shape + 0x24u, -1);
        DS_FIELD_W(s8, shape, 0x25u, -1);
        DS_FIELD_W(s8, shape, 0x26u, 0);

        DS_FIELD_W(ds_ptr, shape, 0x00u, DS_ADDR(data_020fe454));
        DS_FIELD_W(s8, shape, 0x25u, 1);
        DS_FIELD_W(s32, shape, 0x28u, DS_GLOBAL(s32, data_020ff9a8));

        out = DS_VCALL(shape, 0x00u, FnSlot0, shape, other);
        ds_stack_restore(mark);
        return out;
    }
}
