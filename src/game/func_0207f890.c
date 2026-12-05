/* Converted from lsw2-cpp (func_0207f890) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Vec3;

typedef struct {
    s32 v;} Fx;

typedef struct {
    u16 v;} Angle;

typedef struct {
    u8 pad0[8];
    u32 flags;
    u16 flags2;
    u8 pad1[0xB0 - 0xE];
    Vec3 pos;
    u8 pad2[0xCA - 0xBC];
    Angle yaw;
    u8 pad3[0xD0 - 0xCC];
    u8 yaw_dirty;
    u8 pad4[0x6B4 - 0xD1];
    Angle yaw2;} Ent;

typedef struct {
    u8 pad0[4];
    ds_ptr ent;
    s32 path_id;
    u8 pad1[4];
    Fx speed;
    u32 point_idx;
    s32 arg0;
    s32 arg1;
    u16 timer;
    u8 face;
    u8 flat;
    u8 no_path;
    u8 pad4[3];
    Vec3 target;
    Vec3 step;} PathFollower;

typedef struct {
    u8 pad0[0x68];
    ds_ptr game;} Globals;

enum {
    REG_DIVCNT      = 0x04000280,
    REG_DIV_NUMER   = 0x04000290,
    REG_DIV_DENOM   = 0x04000298,
    REG_DIV_RESULT  = 0x040002A0,
    REG_SQRTCNT     = 0x040002B0,
    REG_SQRT_RESULT = 0x040002B4,
    REG_SQRT_PARAM  = 0x040002B8,
    DIV_MODE_64_64  = 2,
    SQRT_MODE_64    = 1,
    HW_BUSY         = 0x8000,
    FLAT_GATE_FLAG  = 0x20, /* entity flag that must be set for the flat (y = 0) step; meaning unknown */
    YAW2_COPY_MASK  = 3,    /* entity flags2 bits that make the yaw also go to +0x6B4; meaning unknown */
    FX_SHIFT        = 12,
    FX_ROUND_UP     = 0xFFF,
};

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_sub(Vec3 *d, const Vec3 *a, const Vec3 *b) {
    s32 z = a->z - b->z;
    s32 y = a->y - b->y;
    s32 x = a->x - b->x;
    d->x  = x;
    d->y  = y;
    d->z  = z;
}

static inline Fx fx(s32 v) {
    Fx r;
    r.v = v;
    return r;
}

static inline s32 fx_mul(s32 a, Fx b) {
    return (s32) (((s64) a * b.v + 0x800) >> 12);
}

static inline void vec_normalize(const Vec3 *src, Vec3 *dst) {
    s64 t;
    s32 sqrt;
    s64 div;

    t = (s64) src->x * src->x;
    t += (s64) src->y * src->y;
    t += (s64) src->z * src->z;
    DS_MMIO_W16(REG_DIVCNT, DIV_MODE_64_64);
    DS_MMIO_W32(REG_DIV_NUMER, 0);                        /* low word of 1<<56 */
    DS_MMIO_W32(REG_DIV_NUMER + 4, 0x01000000);           /* high word of 1<<56 */
    DS_MMIO_W32(REG_DIV_DENOM, (u32) t);                  /* low word of t */
    DS_MMIO_W32(REG_DIV_DENOM + 4, (u32) ((u64) t >> 32));/* high word of t */
    DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) ((u64) t << 2));    /* low word of t<<2 */
    DS_MMIO_W32(REG_SQRT_PARAM + 4, (u32) (((u64) t << 2) >> 32)); /* high word */
    while (DS_MMIO_R16(REG_SQRTCNT) & HW_BUSY) {
    }
    sqrt = (s32) DS_MMIO_R32(REG_SQRT_RESULT);
    while (DS_MMIO_R16(REG_DIVCNT) & HW_BUSY) {
    }
    {
        u32 div_lo = DS_MMIO_R32(REG_DIV_RESULT);         /* low word */
        u32 div_hi = DS_MMIO_R32(REG_DIV_RESULT + 4);     /* high word */
        div = (s64) ((u64) div_hi << 32 | div_lo);
    }
    div *= sqrt;
    dst->x = (s32) ((div * src->x + (1LL << 44)) >> 45);
    dst->y = (s32) ((div * src->y + (1LL << 44)) >> 45);
    dst->z = (s32) ((div * src->z + (1LL << 44)) >> 45);
}

static inline void vec_scale(Vec3 *v, const Fx *len) {
    Fx x, y, z;

    x    = *len;
    v->x = fx_mul(v->x, x);
    y    = *len;
    v->y = fx_mul(v->y, y);
    z    = *len;
    v->z = fx_mul(v->z, z);
}

static inline s32 vec_mag(const Vec3 *v) {
    s64 t;

    t = (s64) v->x * v->x;
    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    DS_MMIO_W16(REG_SQRTCNT, SQRT_MODE_64);
    DS_MMIO_W32(REG_SQRT_PARAM, (u32) ((u64) t << 2));
    DS_MMIO_W32(REG_SQRT_PARAM + 4, (u32) (((u64) t << 2) >> 32));
    while (DS_MMIO_R16(REG_SQRTCNT) & HW_BUSY) {
    }
    return ((s32) DS_MMIO_R32(REG_SQRT_RESULT) + 1) >> 1;
}

static inline Angle angle_of(Fx x, Fx z) {
    Angle a;
    a.v = func_020985d8(x.v, z.v);
    return a;
}

static inline void set_yaw(Ent *e, Angle a) {
    if (e->yaw.v != a.v) {
        e->yaw       = a;
        e->yaw_dirty = 1;
    }
}

static inline Angle get_yaw(Ent *e) {
    Angle a;
    a.v = e->yaw.v;
    return a;
}

/*
 * Aim a path follower at its current waypoint (called by func_0207f6b8 at setup and by func_0207f70c
 * after each waypoint is reached).
 * 1. Unless no_path: fetch waypoint point_idx of path path_id (func_020906a8) into target.
 * 2. delta = target - entity position; with the flat flag and entity flag 0x20 set, delta.y = 0.
 * 3. step = normalized delta (the zero-vector global if delta is zero) scaled by speed; func_0207f70c
 *    copies step to the entity each call.
 * 4. timer = ds_ceil(|delta| / speed) (fx 20.12): the calls left until arrival; func_0207f70c counts it down.
 * 5. If face: entity yaw = func_020985d8(delta.x, delta.z), dirty flag set on change; with any flags2 & 3
 *    bit set the yaw is also copied to +0x6B4.
 */
void func_0207f890(ds_ptr s_va) {
    PathFollower *s = (s_va != 0u) ? DS_PTR(PathFollower, s_va) : NULL;
    Vec3 delta;
    Fx dz, dx;
    Ent *ent;

    if (s->no_path == 0) {
        ds_ptr mark = ds_stack_mark();
        ds_ptr waypoint = ds_stack_alloc(sizeof(Vec3));
        func_020906a8(waypoint, DS_GLOBAL(Globals, data_0210930c).game, s->path_id, s->point_idx);
        vec_set(&s->target, DS_PTR(Vec3, waypoint));
        ds_stack_restore(mark);
    }
    vec_sub(&delta, &s->target, &DS_PTR(Ent, s->ent)->pos);
    if (s->flat != 0 && (DS_PTR(Ent, s->ent)->flags & FLAT_GATE_FLAG) == FLAT_GATE_FLAG) {
        delta.y = 0;
    }
    vec_set(&s->step, &delta);
    if (s->step.x == 0 && s->step.y == 0 && s->step.z == 0) {
        vec_set(&s->step, DS_PTR(Vec3, DS_ADDR(data_020ff9b4)));
    } else {
        vec_normalize(&s->step, &s->step);
    }
    vec_scale(&s->step, &s->speed);
    s->timer = (FX_Div(vec_mag(&delta), s->speed.v) + FX_ROUND_UP) >> FX_SHIFT;
    if (s->face == 0) {
        return;
    }
    dz = fx(delta.z);
    dx = fx(delta.x);
    set_yaw(DS_PTR(Ent, s->ent), angle_of(dx, dz));
    ent = DS_PTR(Ent, s->ent);
    if ((ent->flags2 & YAW2_COPY_MASK) == 0) {
        return;
    }
    ent->yaw2 = get_yaw(ent);
}
