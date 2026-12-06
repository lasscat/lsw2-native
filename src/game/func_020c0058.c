#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    u16 value;
} Angle;

typedef struct {
    Angle angle, unknown_halfword;
    s32 unknown, radius, step;
} Motion;

enum {
    FX32_SHIFT = 0xc,
    FX32_HALF  = 0x800
};

static inline s32 mul(s32 a, s32 b) {
    return (s32)(((s64)a * b + FX32_HALF) >> FX32_SHIFT);
}

static inline Angle add_angle(s32 a, Angle b) {
    Angle result;
    result.value = (u16)(a + b.value);
    return result;
}

static inline void set_angle(Angle *d, Angle v) {
    d->value = v.value;
}

static inline int different(const Vec3 *a, const Vec3 *b) {
    if (a->x != b->x || a->y != b->y || a->z != b->z) {
        return 1;
    }
    return 0;
}

static inline void set(Vec3 *a, const Vec3 *b) {
    if (a != b) {
        a->x = b->x;
        a->y = b->y;
        a->z = b->z;
    }
}

void func_020c0058(ds_ptr arg0, ds_ptr arg1) {
    u32 index           = DS_FIELD_R(u32, arg1, 0x4cu);
    ds_ptr motion_va    = DS_ADDR(data_0210ecf4) + (index << 4);
    Motion *motion      = DS_PTR(Motion, motion_va);
    s32 angle           = (s32)DS_FIELD_R(u16, motion_va, 0u);
    s32 axis            = DS_FIELD_R(s32, arg0, 0x28u);
    const Vec3 *initial = DS_PTR(const Vec3, DS_ADDR(data_020ff9b4));
    s32 slot            = angle >> 4;
    s32 even            = slot * 2;
    s32 odd             = even + 1;
    ds_ptr table_va     = DS_ADDR(data_020f88c4);
    s32 x               = initial->x;
    s32 y               = initial->y;
    s32 z               = initial->z;
    s32 cosine          = DS_FIELD_R(s16, table_va, (u32)(odd * 2));
    s32 sine            = DS_FIELD_R(s16, table_va, (u32)(even * 2));
    Vec3 position;

    switch (axis) {
        case 0:
            y = mul(cosine, motion->radius);
            z = mul(sine, motion->radius);
            break;
        case 1:
            x = mul(cosine, motion->radius);
            z = mul(sine, motion->radius);
            break;
        case 2:
            x = mul(cosine, motion->radius);
            y = mul(sine, motion->radius);
            break;
    }
    {
        Angle inc;
        Angle next;
        inc.value = DS_FIELD_R(u16, arg0, 0x24u);
        next      = add_angle(angle, inc);
        set_angle(&motion->angle, next);
    }
    motion->radius += motion->step;
    {
        s32 pz     = DS_FIELD_R(s32, arg1, 0x2cu) + z;
        s32 py     = DS_FIELD_R(s32, arg1, 0x28u) + y;
        s32 px     = DS_FIELD_R(s32, arg1, 0x24u) + x;
        position.x = px;
        position.y = py;
        position.z = pz;
    }
    if (!different(DS_PTR(const Vec3, arg1 + 0x24u), &position)) {
        return;
    }
    set(DS_PTR(Vec3, arg1 + 0x24u), &position);
    DS_FIELD_W(u8, arg1, 0x45u, 1u);
}
