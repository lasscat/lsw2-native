/* Converted from lsw2-cpp (func_0209b27c) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;} Tri;

typedef struct {
    u16 v;} Ang;

typedef struct {
    s32 v;} Fx;

static inline void tri_set(Tri *d, const Tri *s) {
    if (d != s) {
        d->x = s->x;
        d->y = s->y;
        d->z = s->z;
    }
}

/* Rotates (x, z) of v about the Y axis by -a using the s16 sin/cos table at data_020f88c4. */
static inline void tri_roty(Tri *v, Ang a) {
    u32 idx = (u32)((u16) -a.v >> 4) * 2u;
    s32 s = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), (idx + 1u) * 2u);
    s32 c = DS_FIELD_R(s16, DS_ADDR(data_020f88c4), idx * 2u);
    s32 x = v->x;
    s32 z = v->z;
    s32 nx;
    s32 t;
    t  = (s32) (((s64) z * s + 0x800) >> 12);
    nx = (s32) (((s64) x * c + 0x800) >> 12);
    nx += t;
    v->x = nx;
    t    = (s32) (((s64) x * s + 0x800) >> 12);
    t    = (s32) (((s64) z * c + 0x800) >> 12) - t;
    v->z = t;
}

static inline s32 fx_mul(s32 a, Fx b) {
    return (s32) (((s64) a * b.v + 0x800) >> 12);
}

static inline void tri_scale_x(Tri *v, const Fx *s) {
    v->x = fx_mul(v->x, *s);
}

static inline void tri_scale_xy(Tri *v, const Fx *s) {
    tri_scale_x(v, s);
    v->y = fx_mul(v->y, *s);
}

static inline void tri_scale(Tri *v, const Fx *s) {
    tri_scale_xy(v, s);
    v->z = fx_mul(v->z, *s);
}

/* func_02007f24 writes the fixed-point result to a DS address. */
static inline s32 fx_from(f64 d) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr va = ds_stack_alloc((u32)4);
    s32 *t = DS_PTR(s32, va);
    s32 r;
    func_02007f24(va, d);
    r = *t;
    ds_stack_restore(mark);
    return r;
}

enum {
    CENTRE_X = 0xac000,
    CENTRE_Z = 0x4c000,
    SPAN_X   = 0x88000,
    SPAN_Z   = 0x78000,
    DY_STEP  = 0x32000
};

/*
 * Called by func_0209b0b8 with a position triple (ref) and a per-slot target
 * object.  Takes the scene object picked by the byte at DS_ADDR(data_021027f8) + 0x2a,
 * forms its 0xb0 position minus ref, rotates that about Y by minus the angle
 * at obj + 0xca, scales it by 0.25 and offsets it by (CENTRE_X, CENTRE_Z).
 * If the point lies within half of (SPAN_X, SPAN_Z) of that centre, bit 0 of
 * target + 8 is set, the point is stored at target + 0x4c / + 0x50 and
 * 4 - (dy / DY_STEP) clamped to [0, 8] goes to func_0201b318; otherwise bit 0
 * is cleared.  DS_GLOBAL(s32, data_027e02a4) is toggled before and after.
 */
void func_0209b27c(ds_ptr arg0, ds_ptr ref, ds_ptr target) {
    Tri v;
    s32 px;
    s32 py;
    s32 pz;
    ds_ptr obj;
    s32 vis;
    Fx scale;
    s8 level;
    s32 sx;
    s32 sz;
    ds_ptr scale_mark;
    ds_ptr scale_va;
    s32 *scale_out;
    Ang ang;

    game_state_push_slot(0);
    obj = DS_FIELD_R(ds_ptr, DS_ADDR(data_02109358),
                     (u32)DS_FIELD_R(u8, DS_ADDR(data_021027f8), 0x2a) * 4u);
    px  = DS_FIELD_R(s32, obj, 0xb0);
    py  = DS_FIELD_R(s32, obj, 0xb4);
    pz  = DS_FIELD_R(s32, obj, 0xb8);
    v.x = 0;
    v.y = 0;
    v.z = 0;
    tri_set(&v, DS_PTR(Tri, DS_ADDR(data_020ff9b4)));
    vis = 1;
    {
        Tri t;
        s32 z = pz - DS_FIELD_R(s32, ref, 8);
        s32 y = py - DS_FIELD_R(s32, ref, 4);
        s32 x = px - DS_FIELD_R(s32, ref, 0);
        t.x   = x;
        t.y   = y;
        t.z   = z;
        tri_set(&v, &t);
    }
    ang.v = DS_FIELD_R(u16, obj, 0xca);
    tri_roty(&v, ang);

    scale_mark = ds_stack_mark();
    scale_va = ds_stack_alloc((u32)4);
    scale_out = DS_PTR(s32, scale_va);
    func_02007f24(scale_va, 0.25);
    scale.v = *scale_out;
    tri_scale(&v, &scale);
    sx = v.x + CENTRE_X;
    sz = v.z + CENTRE_Z;

    if (sx < CENTRE_X - (s32) (((s64) fx_from(0.5) * SPAN_X + 0x800) >> 12)) {
        vis = 0;
    } else if (sz < CENTRE_Z - (s32) (((s64) fx_from(0.5) * SPAN_Z + 0x800) >> 12)) {
        vis = 0;
    } else if (sx > CENTRE_X + (s32) (((s64) fx_from(0.5) * SPAN_X + 0x800) >> 12)) {
        vis = 0;
    } else if (sz > CENTRE_Z + (s32) (((s64) fx_from(0.5) * SPAN_Z + 0x800) >> 12)) {
        vis = 0;
    }

    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    if (vis) {
        DS_FIELD_R(u32, target, 8) |= 1;
        DS_FIELD_W(s32, target, 0x4c, sx);
        DS_FIELD_W(s32, target, 0x50, sz);
        level                          = 4;
        level -= FX_Div(DS_FIELD_R(s32, obj, 0xb4) - DS_FIELD_R(s32, ref, 4), DY_STEP) >> 12;
        if (level <= 0) {
            level = 0;
        }
        if (level >= 8) {
            level = 8;
        }
        game_sprite_set_frame(target, level);
    } else {
        DS_FIELD_R(u32, target, 8) &= ~1;
    }
    if (DS_GLOBAL(s32, data_027e02a4) == 0) {
        DS_GLOBAL(s32, data_027e02a4) = 1;
    } else {
        DS_GLOBAL(s32, data_027e02a4) = 0;
    }
    game_state_pop_slot();
    ds_stack_restore(scale_mark);
}
