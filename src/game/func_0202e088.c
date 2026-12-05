/* Converted from lsw2-cpp (func_0202e088) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    s32 v;} Fixed;
typedef struct {
    u16 v;} Half;
typedef struct {
    s32 unk0;
    s32 distance;} ProbeResult;

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s64 t = (s64) src->x * src->x;
    s32 sqrt;
    s64 div;

    t += (s64) src->y * src->y;
    t += (s64) src->z * src->z;

    DS_MMIO_W16(0x04000280u, 2);
    DS_MMIO_W64(0x04000290u, 1LL << 56);
    DS_MMIO_W64(0x04000298u, t);

    DS_MMIO_W16(0x040002B0u, 1);
    DS_MMIO_W64(0x040002B8u, t << 2);

    while (DS_MMIO_R16(0x040002B0u) & 0x8000) {
    }
    sqrt = (s32) DS_MMIO_R32(0x040002B4u);

    while (DS_MMIO_R16(0x04000280u) & 0x8000) {
    }
    div = (s64) DS_MMIO_R64(0x040002A0u);

    div *= sqrt;

    dst->x = (s32) ((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32) ((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32) ((div * src->z + (1LL << 44)) >> 45);
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline void vec_scale3(Vec3 *v, Fixed sx, Fixed sy, Fixed sz) {
    v->x = fx_mul(v->x, sx.v);
    v->y = fx_mul(v->y, sy.v);
    v->z = fx_mul(v->z, sz.v);
}

static inline void vec_scale(Vec3 *v, const Fixed *s) {
    vec_scale3(v, *s, *s, *s);
}

enum {
    ACTOR_POSITION = 0xB0,   /* Vec3 position (Actor layout in caller func_0202e8e4) */
    STEP_DISTANCE  = 0x5000, /* 5.0 in fx12 */
    PROBE_RAISE    = 0x3000, /* 3.0 */
    PROBE_DROP     = 0xF000, /* 15.0 */
    MIN_DISTANCE   = 0x2000, /* 2.0 */
};

/* Step 5.0 units from self towards the actor returned by func_0202cb44(self + 0x5E0)
 * (fx12 positions at +0xB0) and spawn an object depending on what is there:
 * 1. If the word at DS_ADDR(data_0210930c) + 0x3C is set, allocate a 0x28-byte object and
 *    initialise it with func_02044b58(obj, self, &other's position, 1, 0); done.
 * 2. Otherwise take the direction to the other actor (DS_GLOBAL(Vec3, data_020ff9b4) when both
 *    positions coincide, else normalised with the hardware divider / square root),
 *    scale it by 5.0 and add self's position.
 * 3. Probe with func_0204f9bc (world at DS_ADDR(data_0210930c)->+0x68->+0x384, flag 1) from
 *    12.0 below to 3.0 above that point (y axis).
 * 4. Probe distance < 2.0: allocate 0x24 bytes and run func_02031f24 with
 *    func_0202db74's value, func_02062a7c(20, 60), arg1 and 0x38E.
 *    Otherwise allocate 0x40 bytes and run func_02032b44 at self's position
 *    with 2.0 and -1.0. */
ds_ptr func_0202e088(ds_ptr self, s32 arg1) {
    Vec3 dir;
    Fixed reach;
    Fixed speed;
    ds_ptr other;
    ds_ptr p;
    ds_ptr mark;
    ds_ptr otherPos_va;
    ds_ptr result_va;
    ds_ptr from_va;
    ds_ptr to_va;
    ds_ptr reach_va;
    u16 pick;
    s32 dx, dy, dz;

    /* Locals whose addresses are passed as ds_ptr to game functions live in
     * the DS scratch stack; restore before every return. */
    mark        = ds_stack_mark();
    otherPos_va = ds_stack_alloc((u32)sizeof(Vec3));
    result_va   = ds_stack_alloc((u32)sizeof(ProbeResult));
    from_va     = ds_stack_alloc((u32)sizeof(Vec3));
    to_va       = ds_stack_alloc((u32)sizeof(Vec3));
    reach_va    = ds_stack_alloc((u32)sizeof(Fixed));

    other      = func_0202cb44(self + 0x5E0);
    DS_PTR(Vec3, otherPos_va)->x = DS_PTR(Vec3, other + ACTOR_POSITION)->x;
    DS_PTR(Vec3, otherPos_va)->y = DS_PTR(Vec3, other + ACTOR_POSITION)->y;
    DS_PTR(Vec3, otherPos_va)->z = DS_PTR(Vec3, other + ACTOR_POSITION)->z;
    if (DS_FIELD_R(s32, DS_ADDR(data_0210930c), 0x3c) != 0) {
        p = func_0205e80c(0x28, 1, 4);
        if (p == 0) {
            ds_stack_restore(mark);
            return 0u;
        }
        func_02044b58(p, self, otherPos_va, 1, 0);
        ds_stack_restore(mark);
        return p;
    }

    dz    = DS_PTR(Vec3, other + ACTOR_POSITION)->z - DS_PTR(Vec3, self + ACTOR_POSITION)->z;
    dy    = DS_PTR(Vec3, other + ACTOR_POSITION)->y - DS_PTR(Vec3, self + ACTOR_POSITION)->y;
    dx    = DS_PTR(Vec3, other + ACTOR_POSITION)->x - DS_PTR(Vec3, self + ACTOR_POSITION)->x;
    dir.x = dx;
    dir.y = dy;
    dir.z = dz;
    if (dx == 0 && dy == 0 && dz == 0) {
        vec_set(&dir, DS_PTR(const Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(&dir, &dir);
    }
    speed.v = STEP_DISTANCE;
    vec_scale(&dir, &speed);
    dir.x += DS_PTR(Vec3, self + ACTOR_POSITION)->x;
    dir.y += DS_PTR(Vec3, self + ACTOR_POSITION)->y;
    dir.z += DS_PTR(Vec3, self + ACTOR_POSITION)->z;

    DS_PTR(Vec3, to_va)->x   = dir.x;
    DS_PTR(Vec3, to_va)->y   = dir.y + PROBE_RAISE;
    DS_PTR(Vec3, to_va)->z   = dir.z;
    DS_PTR(Vec3, from_va)->x = DS_PTR(Vec3, to_va)->x;
    DS_PTR(Vec3, from_va)->y = DS_PTR(Vec3, to_va)->y - PROBE_DROP;
    DS_PTR(Vec3, from_va)->z = DS_PTR(Vec3, to_va)->z;
    func_0204f9bc(result_va,
                  DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68), 0x384),
                  from_va, to_va, 1);

    if (DS_PTR(ProbeResult, result_va)->distance < MIN_DISTANCE) {
        Half h;
        pick = func_02062a7c(0x14, 0x3C);
        func_0202db74(reach_va, self);
        p = func_0205e80c(0x24, 1, 4);
        if (p == 0) {
            ds_stack_restore(mark);
            return 0u;
        }
        reach.v = DS_PTR(Fixed, reach_va)->v;
        h.v = 0x38E;
        func_02031f24(p, self, (s32)other, (ds_ptr)reach.v, pick, arg1, (u16)h.v);
    } else {
        Fixed b, a;
        p = func_0205e80c(0x40, 1, 4);
        if (p == 0) {
            ds_stack_restore(mark);
            return 0u;
        }
        b.v = -0x1000;
        a.v = 0x2000;
        func_02032b44(p, self, self + ACTOR_POSITION, a.v, 1, 0, 1, 0, b.v);
    }
    ds_stack_restore(mark);
    return p;
}
