/* Converted from lsw2-cpp (func_0208fec8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct Zone {
    s32 unk0;
    Vec3 min;
    Vec3 max;
    u8 pad1C[5];
    u8 disabled;
    u8 pad22[2];} Zone;

typedef struct ZoneSet {
    Zone zones[26];
    u8 pad3A8[0x20];
    u32 count;} ZoneSet;

typedef struct Obj {
    u8 pad0[0xb0];
    Vec3 pos;} Obj;

/* Distance between the three-word vectors at a1 and a2 (hardware square root). */

/* Reads a distance through a const view of the out word. */
static inline s32 dist_get(const s32 *p) {
    return *p;
}

static inline s32 zone_contains(Zone *z, Vec3 *p) {
    if (p->x < z->min.x || p->x > z->max.x || p->z < z->min.z || p->z > z->max.z || p->y < z->min.y || p->y > z->max.y) {
        return 0;
    }
    return 1;
}

enum {
    NEAREST_DIST_START = 0x3e8000, /* 1000.0 in 20.12 fixed point */
};

/* If obj->pos lies inside the box of an enabled zone, passes that zone's index to
 * func_0209007c. Otherwise passes the index of the enabled zone whose box is nearest
 * to obj->pos (distance to the point clamped into the box), or self->count if none
 * is nearer than NEAREST_DIST_START. */
void func_0208fec8(ds_ptr self_va, ds_ptr obj_va) {
    ZoneSet *self = (self_va != 0u) ? DS_PTR(ZoneSet, self_va) : NULL;
    Obj *obj = (obj_va != 0u) ? DS_PTR(Obj, obj_va) : NULL;
    Zone *zone;
    s32 d;
    u32 i;
    Vec3 clamped;
    u32 bestIdx;
    u32 j;
    s32 dist;
    Zone *z;
    s32 best;
    ds_ptr mark;
    ds_ptr d_va;
    ds_ptr clamped_va;

    for (i = 0, z = self->zones; i < self->count; i++, z++) {
        if (!z->disabled && zone_contains(z, &obj->pos)) {
            func_0209007c(self_va, obj_va, (u8) i);
            return;
        }
    }

    clamped.x = 0;
    clamped.y = 0;
    clamped.z = 0;
    best      = NEAREST_DIST_START;
    bestIdx   = self->count;
    mark       = ds_stack_mark();
    d_va       = ds_stack_alloc((u32) sizeof(s32));
    clamped_va = ds_stack_alloc((u32) sizeof(Vec3));
    for (j = 0; j < self->count; j++) {
        zone = &self->zones[j];
        if (zone->disabled) {
            continue;
        }
        if (obj->pos.x < zone->min.x) {
            clamped.x = zone->min.x;
        } else if (obj->pos.x > zone->max.x) {
            clamped.x = zone->max.x;
        } else {
            clamped.x = obj->pos.x;
        }
        if (obj->pos.y < zone->min.y) {
            clamped.y = zone->min.y;
        } else if (obj->pos.y > zone->max.y) {
            clamped.y = zone->max.y;
        } else {
            clamped.y = obj->pos.y;
        }
        if (obj->pos.z < zone->min.z) {
            clamped.z = zone->min.z;
        } else if (obj->pos.z > zone->max.z) {
            clamped.z = zone->max.z;
        } else {
            clamped.z = obj->pos.z;
        }
        DS_FIELD_W(s32, clamped_va, 0u, clamped.x);
        DS_FIELD_W(s32, clamped_va, 4u, clamped.y);
        DS_FIELD_W(s32, clamped_va, 8u, clamped.z);
        func_0202d884(d_va, obj_va + 0xb0u, clamped_va);
        d    = DS_FIELD_R(s32, d_va, 0u);
        dist = dist_get(&d);
        if (d < best) {
            best    = dist;
            bestIdx = j;
        }
    }
    func_0209007c(self_va, obj_va, (u8) bestIdx);
    ds_stack_restore(mark);
}
