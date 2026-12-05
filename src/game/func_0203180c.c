/* Converted from lsw2-cpp (func_0203180c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Fixed {
    s32 value;
} Fixed;

typedef struct Vec3 {
    Fixed x, y, z;
} Vec3;

typedef struct Angle {
    u16 value;
} Angle;

typedef struct Actor {
    ds_ptr vtable;
    u8 pad4[4];
    u32 flags;
    u16 kind;
    u8 pade[0x76];
    s32 state;
    u8 pad88[0x28];
    Vec3 pos;
    u8 padbc[0xe];
    Angle yaw;
} Actor;

enum {
    SQRTCNT_64BIT        = 1,
    SQRTCNT_BUSY         = 0x8000,
    ACTOR_FLAGS_SKIP     = 0x802,
    ACTOR_KIND_STATEFUL  = 4,
    ACTOR_STATE_REQUIRED = 0x10,
    YAW_LIMIT_15_DEG     = 0xaaa
};

static inline Angle angle_make(u16 v) {
    Angle a;
    a.value = v;
    return a;
}

/* Angle (0x10000 = full turn) of the horizontal offset (x, z). */
static inline Angle Atan2(Fixed z, Fixed x) {
    return angle_make((u16)func_020985d8(x.value, z.value));
}

/* Negated angle of y over the horizontal length h. */
static inline Angle Elevation(Fixed y, s32 h) {
    return angle_make((u16)(-(u16)func_020985d8(y.value, h)));
}

static inline void VecSub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    d->z.value = a->z.value - b->z.value;
    d->y.value = a->y.value - b->y.value;
    d->x.value = a->x.value - b->x.value;
}

/* |a - b| as a signed 16-bit angle difference, below limit. */
static inline bool Within(Angle a, Angle b, Angle limit) {
    s32 d = (s16)(u16)(a.value - b.value);
    if (d < 0) {
        d = -d;
    }
    return (u16)d < limit.value;
}

/* ds_sqrt(x*x + z*z) for fx32 x, z via the SQRT unit: the 64-bit square sum is
   shifted to 26 fraction bits, the 32-bit root rounded back to 12. */
static inline s32 HorizontalLength(s32 x, s32 z) {
    s64 t = (s64)x * x;
    t += (s64)z * z;
    DS_MMIO_W16(DS_REG_SQRTCNT, SQRTCNT_64BIT);
    DS_MMIO_W64(DS_REG_SQRT_PARAM, (u64)(t << 2));
    while ((DS_MMIO_R16(DS_REG_SQRTCNT) & SQRTCNT_BUSY) != 0u) {
    }
    return (s32)(DS_MMIO_R32(DS_REG_SQRT_RESULT) + 1u) >> 1;
}

/*
 * Returns the nearest actor in the current list (DS_ADDR(data_021019f4) entry
 * DS_GLOBAL(s32, data_027e02a4), 0x38-byte records) whose kind bits intersect mask, that has
 * no ACTOR_FLAGS_SKIP flag and lies within radius (whole units, compared on
 * squared distance of the >>12 position offsets) of controller->actor.
 * Kinds with bits 0-1 must also pass func_0202d7f8 (given both actors' v44
 * results); kind 4 must be in state 0x10. With angles set, the actor must also
 * be within 15 degrees of the controller's yaw and its elevation within limit
 * of pitch. Returns 0 when none qualifies.
 */
ds_ptr func_0203180c(ds_ptr controller, u32 mask, s32 radius, s32 angles, s32 pitch, s32 limit) {
    ds_ptr best = 0u;
    s32 nearest = radius * radius;
    ds_ptr self_actor_va = DS_FIELD_R(ds_ptr, controller, 4u);
    s32 tag = DS_VCALL(self_actor_va, 0x44u, s32 (*)(ds_ptr), self_actor_va);
    ds_ptr list_va = DS_ADDR(data_021019f4) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u;
    ds_ptr node_va;
    s32 distance;

    for (node_va = DS_FIELD_R(ds_ptr, list_va, 4u); node_va != 0u;
         node_va = DS_FIELD_R(ds_ptr, node_va, 4u)) {
        ds_ptr actor_va = DS_FIELD_R(ds_ptr, node_va, 0u);
        Actor *actor = DS_PTR(Actor, actor_va);
        u32 kind = actor->kind;
        if (!(mask & kind) || (actor->flags & ACTOR_FLAGS_SKIP)) {
            continue;
        }
        if (kind & 3u) {
            if (func_0202d7f8(DS_FIELD_R(ds_ptr, controller, 4u), tag, actor_va,
                              DS_VCALL(actor_va, 0x44u, s32 (*)(ds_ptr), actor_va))) {
                goto valid;
            }
            continue;
        }
        if (kind == ACTOR_KIND_STATEFUL && actor->state != ACTOR_STATE_REQUIRED) {
            continue;
        }
    valid: {
        Actor *self_actor = DS_PTR(Actor, DS_FIELD_R(ds_ptr, controller, 4u));
        Vec3 d;
        VecSub(&d, &actor->pos, &self_actor->pos);
        distance = (d.x.value >> 12) * (d.x.value >> 12) + (d.y.value >> 12) * (d.y.value >> 12) +
                   (d.z.value >> 12) * (d.z.value >> 12);
        if (distance >= nearest) {
            continue;
        }
        if (angles != 0) {
            Fixed dz = d.z;
            Fixed dx = d.x;
            if (!Within(self_actor->yaw, Atan2(dz, dx), angle_make(YAW_LIMIT_15_DEG))) {
                continue;
            }
            if (!Within(angle_make((u16)pitch),
                        Elevation(d.y, HorizontalLength(d.x.value, d.z.value)),
                        angle_make((u16)limit))) {
                continue;
            }
        }
        nearest = distance;
        best = actor_va;
    }
    }
    return best;
}
