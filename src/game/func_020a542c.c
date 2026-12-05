/* Converted from lsw2-cpp (func_020a542c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Vec3 {
    s32 x, y, z;} Vec3;

typedef struct Vec3s {
    s16 x, y, z;} Vec3s;

typedef struct Fx {
    s32 v;} Fx;

typedef struct Obj {
    u8 pad0[0x28];
    Vec3 cur_pos;              /* 0x28 */
    u8 pad34[0x21c - 0x34];
    ds_ptr points; /* 0x21c */
    ds_ptr alt_points; /* 0x220 */
    Vec3 apply_pos;            /* 0x224 */
    Vec3 path_pos;               /* 0x230 */
    u8 placed;                /* 0x23c */
    u8 use_path_pos;                /* 0x23d */
    u8 pad23e[0x293 - 0x23e];
    u8 near_idx;
    u8 next_idx;
    u8 lo_idx;
    u8 hi_idx;
    u8 next_valid;
    u8 near_valid;
    u8 pad299[3];
    Vec3 v29c;              /* 0x29c */
    s32 s2a8;
    s32 s2ac;
    Vec3 path_offset;            /* 0x2b0 */
    u8 pad2bc[0x2d4 - 0x2bc];
    u8 b2d4;
    u8 pad2d5[0x374 - 0x2d5];
    ds_ptr p374;
    u8 pad378[0x3d9 - 0x378];
    u8 b3d9;} Obj;

/* All-zero Vec3 in .rodata. */
enum {
    FX_SHIFT = 12,
};   /* s16 point coordinates -> 20.12 fixed point */

static inline void vec_set(Vec3 *d, const Vec3 *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* Widens an s16 point (entries of the list read by func_02067b48) to a
 * fixed-point Vec3 in d and returns d. */
static inline Vec3 *point_to_fx(Vec3 *d, const Vec3s *s) {
    s32 z = s->z << FX_SHIFT;
    s32 y = s->y << FX_SHIFT;
    s32 x = s->x << FX_SHIFT;
    d->x  = x;
    d->y  = y;
    d->z  = z;
    return d;
}

static inline Vec3 *get_cur_pos(Obj *o) {
    return &o->cur_pos;
}

/* Same copy as vec_set, but s->x is read before the alias test. */
static inline void vec_set2(Vec3 *d, const Vec3 *s) {
    s32 x = s->x;
    if (d != s) {
        d->x = x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* Stages either the path position or the current position and hands it to
 * func_020a9634 (which writes it to cur_pos and raises the flag at 0x49 when
 * it changed), then marks the object as placed. */
static inline void apply_path_pos(ds_ptr self, Obj *o) {
    ds_ptr applyPosVa = (u32)self + 0x224u;
    if (o->use_path_pos) {
        vec_set(&o->apply_pos, &o->path_pos);
    } else {
        vec_set(&o->apply_pos, get_cur_pos(o));
    }
    func_020a9634(self, applyPosVa);
    o->placed = 1;
}

/* Per-frame path update.
 * 1. Run func_020a3c80 on v29c and fetch the reference position (func_020aa794).
 * 2. Once placed, re-apply path_pos.
 * 3. Cache the nearest point index (func_020a9804) and the next index
 *    (func_020a96c8) the first time through.
 * 4. A list with at most one point: snap path_pos to that point and place
 *    the object once.
 * 5. Otherwise refresh both indices (func_020aa574), sort them into
 *    lo_idx/hi_idx, sample the segment on points (or alt_points when set),
 *    add path_offset, store the result in path_pos and place the object once. */
void func_020a542c(ds_ptr self_va) {
    ds_ptr self = self_va;
    Obj *o = DS_PTR(Obj, self);
    ds_ptr mark = ds_stack_mark();
    ds_ptr ref_posVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr ref_pos2Va = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr segAVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr segBVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr segCVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr altAVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr altBVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr altCVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr resultVa = ds_stack_alloc((u32)sizeof(Vec3));
    ds_ptr tVa = ds_stack_alloc((u32)sizeof(Fx));
    ds_ptr rVa = ds_stack_alloc((u32)sizeof(Fx));
    ds_ptr okVa = ds_stack_alloc((u32)sizeof(u8));

    Vec3 *ref_pos = DS_PTR(Vec3, ref_posVa);
    Vec3 *ref_pos2 = DS_PTR(Vec3, ref_pos2Va);
    Vec3 *seg_a = DS_PTR(Vec3, segAVa);
    Vec3 *seg_b = DS_PTR(Vec3, segBVa);
    Vec3 *seg_c = DS_PTR(Vec3, segCVa);
    Vec3 *alt_a = DS_PTR(Vec3, altAVa);
    Vec3 *alt_b = DS_PTR(Vec3, altBVa);
    Vec3 *alt_c = DS_PTR(Vec3, altCVa);
    Vec3 *result = DS_PTR(Vec3, resultVa);
    Fx *t = DS_PTR(Fx, tVa);
    Fx *r = DS_PTR(Fx, rVa);
    u8 *ok = DS_PTR(u8, okVa);
    Vec3 snap;
    Vec3s *point;

    ds_ptr applyPosVa = (u32)self + 0x224u;
    ds_ptr v29cVa = (u32)self + 0x29cu;
    ds_ptr nearIdxVa = (u32)self + 0x293u;
    ds_ptr nextIdxVa = (u32)self + 0x294u;
    ds_ptr loIdxVa = (u32)self + 0x295u;
    ds_ptr hiIdxVa = (u32)self + 0x296u;

    func_020a3c80(self, v29cVa, DS_GLOBAL(ds_vec3, data_020ff9b4), o->s2a8, o->s2ac);
    ref_pos->x = 0;
    ref_pos->y = 0;
    ref_pos->z = 0;
    func_020aa794(self, ref_posVa);
    if (o->placed) {
        vec_set2(&o->apply_pos, &o->path_pos);
        func_020a9634(self, applyPosVa);
    }
    if (o->near_valid == 0) {
        o->near_idx   = (u8)func_020a9804((s32)self, (s32)ref_posVa);
        o->near_valid = 1;
    }
    if (o->next_valid == 0 && o->near_valid != 0) {
        o->next_idx   = (u8)func_020a96c8(self, (u32)o->near_idx, ref_posVa);
        o->next_valid = 1;
    }
    if (func_02067b54(o->points) <= 1) {
        point            = DS_PTR(Vec3s, (ds_ptr)func_02067b48(o->points, (s32)o->near_idx));
        o->next_valid = 0;
        if (o->placed) {
            ds_stack_restore(mark);
            return;
        }
        vec_set(&o->path_pos, point_to_fx(&snap, point));
        apply_path_pos(self, o);
        ds_stack_restore(mark);
        return;
    }
    func_020aa574(self, o->near_idx, o->next_idx, nearIdxVa, nextIdxVa);
    o->lo_idx = o->near_idx;
    o->hi_idx = o->next_idx;
    if (o->lo_idx > o->hi_idx) {
        u8 tmp       = o->lo_idx;
        o->lo_idx = o->hi_idx;
        o->hi_idx = tmp;
    }
    ref_pos2->x = 0;
    ref_pos2->y = 0;
    ref_pos2->z = 0;
    func_020aa794(self, ref_pos2Va);
    t->v = 0;
    if (o->b3d9) {
        func_020a59dc(self, (s32)loIdxVa, (s32)hiIdxVa, (s32)tVa, (s32)ref_pos2Va);
    }
    seg_a->x = 0;
    seg_a->y = 0;
    seg_a->z = 0;
    seg_b->x = 0;
    seg_b->y = 0;
    seg_b->z = 0;
    seg_c->x = 0;
    seg_c->y = 0;
    seg_c->z = 0;
    func_020a6bb4(self, o->points, segAVa, segBVa, segCVa, o->lo_idx, o->hi_idx);
    if (o->b3d9 == 0) {
        func_020a6a9c(rVa, self, segAVa, ref_pos2Va, segCVa);
        *t = *r;
    }
    alt_c->x = 0;
    alt_c->y = 0;
    alt_c->z = 0;
    alt_a->x = 0;
    alt_a->y = 0;
    alt_a->z = 0;
    alt_b->x = 0;
    alt_b->y = 0;
    alt_b->z = 0;
    if (o->alt_points) {
        func_020a6bb4(self, o->alt_points, altAVa, altBVa, altCVa, o->lo_idx, o->hi_idx);
    }
    result->x = 0;
    result->y = 0;
    result->z = 0;
    if (o->alt_points == 0) {
        func_020a6a18(self, resultVa, segAVa, segCVa, tVa);
    } else {
        func_020a6a18(self, resultVa, altAVa, altCVa, tVa);
    }
    *ok = 1;
    if (o->p374) {
        if (o->alt_points == 0) {
            func_020a5d88(self, o->points, resultVa, okVa, segAVa, segBVa, tVa, segCVa);
        } else {
            func_020a5d88(self, o->alt_points, resultVa, okVa, altAVa, altBVa, tVa, altCVa);
        }
    }
    if (o->b2d4 && *ok) {
        ds_vec3 a;
        ds_vec3 b;
        Vec3 *src_a = (o->alt_points == 0) ? seg_a : alt_a;
        Vec3 *src_b = (o->alt_points == 0) ? seg_b : alt_b;
        a.x = src_a->x;
        a.y = src_a->y;
        a.z = src_a->z;
        b.x = src_b->x;
        b.y = src_b->y;
        b.z = src_b->z;
        func_020a6cac(self, resultVa, t->v, a, b,
                      (o->alt_points == 0) ? o->points : o->alt_points);
    }
    result->x += o->path_offset.x;
    result->y += o->path_offset.y;
    result->z += o->path_offset.z;
    vec_set(&o->path_pos, result);
    if (o->placed) {
        ds_stack_restore(mark);
        return;
    }
    apply_path_pos(self, o);
    ds_stack_restore(mark);
}
