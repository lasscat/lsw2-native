/* Converted from lsw2-cpp (func_0204cdb0) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;} Vec3;

// Partial interface: declarations only, the original vtables remain in the ROM data.
/* Lowered decl-only C++ vtable class Shape to DS_VCALL */

// Constructors in plain-name form: the vtables stay in the ROM data, so the vptr is set by hand.
struct ShapeData {
    ds_ptr vtbl;
    Vec3 pos;
    s32 f10, f14, f18, f1c, f20;
    s8 f24;
    s8 type;
    s8 f26;

    ShapeData(Vec3 p) {
        vtbl  = DS_ADDR(data_020fcd18);
        pos.x = p.x;
        pos.y = p.y;
        pos.z = p.z;
        f10   = 0;
        f14   = 0;
        f18   = 0;
        f1c   = 0;
        f20   = 0;
        func_0200af88(&f24, -1);
        type = -1;
        f26  = 0;
    }
};

struct SphereData : ShapeData {
    s32 radius;

    SphereData(Vec3 p) :
        ShapeData(p) {
        vtbl   = DS_ADDR(data_020fe454);
        type   = 1;
        radius = DS_GLOBAL(s32, data_020ff9a8);
    }
};

typedef struct Capsule {
    ds_ptr vtable;
    Vec3 pos;
    s32 pad[6];
    s32 halfHeight;
    s32 radius;} Capsule;

// Slot 0 of the vtable at data_020fe484. Builds a local sphere at the end of the axis picked by the sign of
// other[1] (pos.y +/- halfHeight) and forwards through its vtable DS_ADDR(data_020fe454), whose slot 0 is func_0204cf4c.
ds_vec3 func_0204cdb0(ds_ptr capsule_va, ds_ptr other) {
    Capsule *capsule = (capsule_va != 0u) ? DS_PTR(Capsule, capsule_va) : NULL;
    if (other[1] > 0) {
        // FAKE: volatile local forces the target's never-read store of capsule->radius to [sp+4].
        volatile s32 r = capsule->radius;
        Vec3 center;
        s32 y = capsule->pos.y;
        y += capsule->halfHeight;
        center.x = capsule->pos.x;
        center.y = y;
        center.z = capsule->pos.z;
        SphereData sphere(center);
        ds_ptr shape = (ds_ptr)&sphere;
        return DS_VCALL(shape, 0x00u, s32 (*)(ds_ptr, ds_ptr), shape, other);
    } else {
        // FAKE: volatile local forces the target's never-read store of capsule->radius to [sp].
        volatile s32 r = capsule->radius;
        Vec3 center;
        s32 y = capsule->pos.y;
        y -= capsule->halfHeight;
        center.x = capsule->pos.x;
        center.y = y;
        center.z = capsule->pos.z;
        SphereData sphere(center);
        ds_ptr shape = (ds_ptr)&sphere;
        return DS_VCALL(shape, 0x00u, s32 (*)(ds_ptr, ds_ptr), shape, other);
    }
}
