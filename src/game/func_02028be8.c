/* Converted from lsw2-cpp (func_02028be8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} H;

typedef struct {
    s32 v;} Fx;

typedef struct {
    Fx x;
    Fx y;
    Fx z;} Vec3;

typedef struct {
    u8 pad0[0xb0];
    Vec3 pos;
    u8 padbc[0xe];
    H yaw;} Ent;

typedef struct {
    u8 pad0[0xc8];
    H pitch;
    H yaw;
    u8 pad[4];
    u8 dirty;} State;

typedef struct {
    ds_ptr a;
    u32 pad4;
    ds_ptr link;
    u32 pad;
    u32 pad2;
    ds_ptr st;
    u32 pad3;
    s32 count;} Ctl;

/* ARM: ldr r5,[r4,#8]; cmp r5,#0; subne r5,r5,#4 (link slot, -4 when nonzero). */
static inline Ent *linked(Ctl *c) {
    ds_ptr e = c->link;
    if (e != 0u) {
        e -= 4u;
    }
    return DS_PTR(Ent, e);
}

static inline void set_yaw(State *s, H y) {
    if (s->yaw.v != y.v) {
        s->yaw.v = y.v;
        s->dirty = 1;
    }
}

static inline void set_pitch(State *s, H p) {
    if (s->pitch.v != p.v) {
        s->pitch.v = p.v;
        s->dirty   = 1;
    }
}

static inline Vec3 *vec_sub(Vec3 *o, const Vec3 *p, const Vec3 *q) {
    s32 z  = p->z.v - q->z.v;
    s32 y  = p->y.v - q->y.v;
    s32 x  = p->x.v - q->x.v;
    o->x.v = x;
    o->y.v = y;
    o->z.v = z;
    return o;
}

static inline s16 atan2fx(Fx y, s32 x) {
    return func_020985d8(y.v, x);
}

static inline H ang_make(u16 v) {
    H r;
    r.v = v;
    return r;
}

static inline int ang_lt(H a, H b) {
    return a.v < b.v;
}

static inline H *ang_set(H *o, u16 v) {
    o->v = v;
    return o;
}

/* The compare is unsigned (the target emits cmp/rsblo against 0), so the
 * negating branch never runs: the result is always a. */
static inline H *ang_abs(H *out, H a) {
    H z = ang_make(0);
    if (ang_lt(a, z)) {
        return ang_set(out, -a.v);
    }
    return ang_set(out, a.v);
}

/* ARM: r0=&tmp (sp+12), r1=link-4, r2=c->a. The out buffer is a local DS
 * address, so it stays a ds_ptr until the callee translates it. */
static inline ds_ptr yaw_to(ds_ptr out_va, ds_ptr from, ds_ptr to) {
    func_020290e0(out_va, (s32)from, (s32)to);
    return out_va;
}

static inline void ang_sub(H *out, const H *a, H b) {
    if (a) {
        out->v = a->v - b.v;
    }
}

static inline void face_diff(H *out, ds_ptr tmp_va, Ctl *c) {
    H y = linked(c)->yaw;
    ang_sub(out, DS_PTR(H, yaw_to(tmp_va, ds_host_to_va(linked(c)), c->a)), y);
}

/*
 * Refreshes c->st from the entities c->a and linked(c) (c->link minus 4 bytes).
 * - Creates c->st with func_02028db8 when it is NULL.
 * - Copies linked(c)->yaw into st->yaw and stores
 *   -func_020985d8(d.y, ds_sqrt(d.x * d.x + d.z * d.z)), d = c->a->pos -
 *   linked(c)->pos, into st->pitch; each changed field sets st->dirty = 1.
 * - Returns if c->count > 0. Else diff = func_020290e0(linked(c), c->a) -
 *   linked(c)->yaw; if diff is not above DS_GLOBAL(H, data_020fdbb0), calls
 *   func_02028f04(c), then func_02028ea8(c, linked(c), c->a).
 */
void func_02028be8(ds_ptr c_va) {
    Ctl *c = DS_PTR(Ctl, c_va);
    Vec3 d;
    H pitch;
    H ad;
    H diff;
    ds_ptr tmp_mark;
    ds_ptr tmp_va;
    s64 t;
    s32 root;

    if (c->st == 0) {
        func_02028db8(c_va);
    }
    set_yaw(DS_PTR(State, c->st), linked(c)->yaw);
    vec_sub(&d, &DS_PTR(Ent, c->a)->pos, &linked(c)->pos);
    t  = (s64) d.x.v * d.x.v;
    t += (s64) d.z.v * d.z.v;
    /* ARM literal 0x040002b0 (SQRTCNT): strh #1, then two word writes of
     * (u64)t << 2 to 0x040002b8/0x040002bc, poll halfword busy at 0x040002b0,
     * then read the rounded result as a word from 0x040002b4. */
    DS_MMIO_W16(0x040002B0, 1);
    DS_MMIO_W32(0x040002B8, (u32) ((u64) t << 2));
    DS_MMIO_W32(0x040002BC, (u32) (((u64) t << 2) >> 32));
    while (DS_MMIO_R16(0x040002B0) & 0x8000) {
    }
    root    = ((s32) DS_MMIO_R32(0x040002B4) + 1) >> 1;
    pitch.v = -(u16) atan2fx(d.y, root);
    set_pitch(DS_PTR(State, c->st), pitch);
    if (c->count > 0) {
        return;
    }
    tmp_mark = ds_stack_mark();
    tmp_va   = ds_stack_alloc((u32)sizeof(H));
    face_diff(&diff, tmp_va, c);
    if (ang_abs(&ad, diff)->v > DS_GLOBAL(H, data_020fdbb0).v) {
        ds_stack_restore(tmp_mark);
        return;
    }
    ds_stack_restore(tmp_mark);
    func_02028f04(c_va);
    func_02028ea8(c_va, (s32)ds_host_to_va(linked(c)), (s32)c->a);
}
