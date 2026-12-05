/* Converted from lsw2-cpp (func_01ffa188) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

/* Collision shape hanging off an entity at +0x20; the probe moves its
 * position (+0x04..+0x0c) by the caller's offset during the tests. */
typedef struct Shape {
    u8 pad[0x4];
    Vec3 pos; /* 0x04 */
    u8 pad10[0x26 - 0x10];
    u8 f26;   /* 0x26: nonzero = shape takes part in overlap tests */
} Shape;

typedef struct Ent {
    u8 pad0[0x8];
    u32 flags;    /* 0x08 */
    u8 padc[0x20 - 0xc];
    ds_ptr shape; /* 0x20 */
    u8 pad24[0x84 - 0x24];
    s32 group;    /* 0x84: index into the group mask table */
} Ent;

enum {
    REQUIRED_FLAG = 0x4u,      /* flags bit that must be set */
    EXCLUDE_FLAGS = 0x200002u  /* any of these bits skips the entity */
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_add(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z + b->z;
    s32 y = a->y + b->y;
    s32 x = a->x + b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

/* Nonzero when `other` passes the flag, self and group filters and its
 * shape overlaps `shape`. */
static inline s32 can_hit(ds_ptr self_va, const Ent *self, ds_ptr other_va, ds_ptr shape_va) {
    const Ent *other = DS_PTR(const Ent, other_va);
    u32 flags = other->flags;
    ds_ptr other_shape_va = other->shape;

    if ((flags & REQUIRED_FLAG) != REQUIRED_FLAG) {
        return 0;
    }
    if (flags & EXCLUDE_FLAGS) {
        return 0;
    }
    if (self_va == other_va) {
        return 0;
    }
    if (other_shape_va == 0u || DS_PTR(const Shape, other_shape_va)->f26 == 0u) {
        return 0;
    }
    if (!(DS_PTR(const u32, DS_ADDR(data_027e007c))[self->group] & (1u << other->group))) {
        return 0;
    }
    return func_01ff84bc(shape_va, other_shape_va);
}

/* Probe: move `shape` by `delta`, walk the grid cells around `self` and
 * return the first entity whose shape overlaps it (0 if none). The
 * shape's position is restored before returning. */
ds_ptr func_01ffa188(ds_ptr self_va, ds_ptr shape_va, ds_ptr delta_va) {
    const Ent *self = DS_PTR(const Ent, self_va);
    Shape *shape = DS_PTR(Shape, shape_va);
    const Vec3 *delta = DS_PTR(const Vec3, delta_va);
    Vec3 saved;
    Vec3 moved;
    ds_ptr sp_mark = ds_stack_mark();
    ds_ptr it_va = ds_stack_alloc(0x18u);
    ds_ptr link_va;

    saved.x = shape->pos.x;
    saved.y = shape->pos.y;
    saved.z = shape->pos.z;
    vec_add(&moved, &saved, delta);
    vec_set(&shape->pos, &moved);
    func_02055530(it_va, (s32)DS_ADDR(data_021094ac), self_va);
    while (!func_02055684(it_va)) {
        for (link_va = (ds_ptr)func_02055660(it_va); link_va != 0u; link_va = DS_FIELD_R(ds_ptr, link_va, 4u)) {
            ds_ptr other_va = DS_FIELD_R(ds_ptr, link_va, 0u);
            if (can_hit(self_va, self, other_va, shape_va)) {
                vec_set(&shape->pos, &saved);
                ds_stack_restore(sp_mark);
                return other_va;
            }
        }
        func_02055630(it_va);
    }
    vec_set(&shape->pos, &saved);
    ds_stack_restore(sp_mark);
    return 0u;
}
