/* Converted from lsw2-cpp (func_0202dcfc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x, y, z;} Vec3;
typedef struct {
    s32 value;} Fixed;
typedef struct {
    s32 v;} WordArg;
typedef struct {
    u16 value;} Angle;
typedef struct {
    u8 count;
    u8 links[4][2];
    u8 pad09[0xb];
    Vec3 pos;
    s32 radius;} Node;
typedef struct {
    u8 data[0x58];} Walker;
typedef struct {
    ds_ptr obj;
    s32 dist;} SearchResult;
typedef struct {
    u8 unknown00[0xb0];
    Vec3 position;
    Vec3 scale;
    u16 rotation[4];
    u8 unknown0d0[0xe8];
    s32 field1b8;} Actor;

/* 1.0 in the 20.12 fixed-point format used by fx_mul/fxm (round 0x800, >> 12). */
enum {
    FX_ONE = 0x1000
};

/* Returns a random value in 0..max (the callee scales a 15-bit random number
 * by max + 1). The parameter is a u16: this caller zero-extends the argument,
 * and other callers cast theirs to u16. */

static inline Vec3 *node_pos(Node *n) {
    return &n->pos;
}

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

static inline void vec_add(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    s32 z  = a->z + b->z;
    s32 y  = a->y + b->y;
    s32 x  = a->x + b->x;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline Angle deg_to_angle(s32 deg) {
    Angle a;
    a.value = (deg << 16) / 360;
    return a;
}

static inline u16 angle_add(u16 base, Angle off) {
    return base + off.value;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline void vec_scale3(Vec3 *v, Fixed sx, Fixed sy, Fixed sz) {
    v->x = fx_mul(v->x, sx.value);
    v->y = fx_mul(v->y, sy.value);
    v->z = fx_mul(v->z, sz.value);
}

static inline void vec_scale(Vec3 *v, const Fixed *s) {
    vec_scale3(v, *s, *s, *s);
}

static inline void dir_u(Vec3 *v, s32 idx) {
    u32 i0 = (u32)idx * 2u;
    u32 i1 = (u32)idx * 2u + 1u;
    s64 s, c;
    /* ARM LDRSH [table, r3, lsl #1] / [table, r1, lsl #1] (s16 pairs). */
    s    = (s64)DS_PTR(const s16, DS_ADDR(data_020f88c4))[i0];
    s    = (s * FX_ONE + 0x800) >> 12;
    c    = (s64)DS_PTR(const s16, DS_ADDR(data_020f88c4))[i1];
    c    = (c * FX_ONE + 0x800) >> 12;
    v->x = (s32) s;
    v->y = 0;
    v->z = (s32) c;
}

static inline s32 fxm(s32 a, Fixed b) {
    s64 r;
    r = (s64) a * b.value;
    r = (r + 0x800) >> 12;
    return (s32) r;
}

ds_ptr func_0202dcfc(ds_ptr actor_va) {
    Actor *actor = (actor_va != 0u) ? DS_PTR(Actor, actor_va) : NULL;
    ds_ptr mark;
    ds_ptr walker_va;
    ds_ptr pos_va;
    ds_ptr factor_va;
    ds_ptr result_va;
    ds_ptr bottom_va;
    ds_ptr top_va;
    ds_ptr dest_va;
    Vec3 *pos;
    Fixed *factor;
    SearchResult *result;
    Vec3 *bottom;
    Vec3 *top;
    Vec3 *dest;
    s32 last;
    ds_ptr node;
    s32 tries;
    ds_ptr other;
    u16 angle;
    ds_ptr p;
    Fixed dist;
    WordArg radius;
    Fixed limit;
    Vec3 dir;

    mark       = ds_stack_mark();
    walker_va  = ds_stack_alloc((u32)sizeof(Walker));
    pos_va     = ds_stack_alloc((u32)sizeof(Vec3));
    factor_va  = ds_stack_alloc((u32)sizeof(Fixed));
    result_va  = ds_stack_alloc((u32)sizeof(SearchResult));
    bottom_va  = ds_stack_alloc((u32)sizeof(Vec3));
    top_va     = ds_stack_alloc((u32)sizeof(Vec3));
    dest_va    = ds_stack_alloc((u32)sizeof(Vec3));
    pos     = DS_PTR(Vec3, pos_va);
    factor  = DS_PTR(Fixed, factor_va);
    result  = DS_PTR(SearchResult, result_va);
    bottom  = DS_PTR(Vec3, bottom_va);
    top     = DS_PTR(Vec3, top_va);
    dest    = DS_PTR(Vec3, dest_va);

    if (DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x3cu) != 0u) {
        func_02027080(walker_va);
        node = func_02027124(walker_va, actor_va + 0xb0u);
        if (node != 0u) {
            /* Node.pos is at byte 0x14, Node.radius at 0x20, Node.count at 0x00. */
            pos->x    = DS_FIELD_R(s32, node, 0x14u + 0u);
            pos->y    = DS_FIELD_R(s32, node, 0x14u + 4u);
            pos->z    = DS_FIELD_R(s32, node, 0x14u + 8u);
            radius.v = DS_FIELD_R(s32, node, 0x20u);
            if (func_0200aef8(actor_va + 0xb0u,
                              pos_va, radius.v) != 0 &&
                DS_FIELD_R(u8, node, 0u) != 0) {
                last = (s32) DS_FIELD_R(u8, node, 0u) - 1;
                for (tries = 2; tries != 0; tries--) {
                    u32 r   = (u32) func_02062ae4(last);
                    u32 idx = (u32) DS_FIELD_R(u8, node, 1u + (r << 1));
                    ds_ptr nav = DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x3cu);
                    other = DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, nav, 0u), idx * 4u);
                    if (func_02027098(walker_va,
                                      (s32)(node + 0x14u),
                                      (s32)(other + 0x14u),
                                      actor->field1b8) != 0) {
                        vec_set(pos, node_pos(DS_PTR(Node, other)));
                        break;
                    }
                }
            }
            p = func_0205e80c(0x28, 1, 4);
            if (p == 0u) {
                ds_stack_restore(mark);
                return 0u;
            }
            func_02044b58(p, (s32)actor_va, pos_va, 1, 0);
            ds_stack_restore(mark);
            return p;
        }
    }
    angle      = angle_add(actor->rotation[1], deg_to_angle(func_02062a7c(-60, 60)));
    dist.value = func_02062a7c(1, 1000) << 12;
    func_02007f24(factor_va, 0.01);
    dist.value = fxm(dist.value, *factor);
    dir_u(&dir, angle >> 4);
    vec_scale(&dir, &dist);
    vec_add(top, &actor->position, &dir);
    top->y += 0x3000;
    bottom->x = top->x;
    bottom->y = top->y - 0xf000;
    bottom->z = top->z;
    func_0204f9bc(result_va,
                  DS_FIELD_R(ds_ptr, DS_FIELD_R(ds_ptr, DS_ADDR(data_0210930c), 0x68u), 0x384u),
                  bottom_va, top_va, 1);
    if (result->dist < 0x2000) {
        p = func_0205e80c(0x40, 1, 4);
        if (p == 0u) {
            ds_stack_restore(mark);
            return 0u;
        }
        {
            Fixed speed;
            limit.value = -FX_ONE;
            speed.value = FX_ONE;
            vec_add(dest, &actor->position, &dir);
            func_02032b44(p, (s32)actor_va, dest_va, speed.value, 1, 0, 1, 0, limit.value);
        }
        ds_stack_restore(mark);
        return p;
    }
    p = func_0205e80c(0x40, 1, 4);
    if (p == 0u) {
        ds_stack_restore(mark);
        return 0u;
    }
    {
        Fixed speed;
        limit.value = -FX_ONE;
        speed.value = FX_ONE;
        func_02032b44(p, (s32)actor_va, actor_va + 0xb0u, speed.value, 1, 0, 1, 0, limit.value);
    }
    ds_stack_restore(mark);
    return p;
}
