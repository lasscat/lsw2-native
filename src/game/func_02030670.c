/* Converted from lsw2-cpp (func_02030670) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u16 v;} Ang;

static inline void ang_set(Ang *a, u16 x) {
    a->v = x;
}

static inline void ang_copy(Ang *dst, const Ang *src) {
    *dst = *src;
}

static inline u16 ang_diff(const Ang *a, Ang b) {
    return a->v - b.v;
}

static inline void n_sub_lt(u16 *d, Ang step, s32 lo, Ang *lim) {
    Ang l, r, a;
    r.v = *d - step.v;
    a = r;
    *d = a.v;
    if (*(s16 *) &a < lo) {
        ang_set(lim, lo);
        l = *lim;
        *d = l.v;
    }
}

static inline void n_add_gt(u16 *d, Ang step, s32 lo, Ang *lim) {
    Ang l, r, a;
    r.v = *d + step.v;
    a = r;
    *d = a.v;
    if (*(s16 *) &a > lo) {
        ang_set(lim, lo);
        l = *lim;
        *d = l.v;
    }
}

static inline void ang_add_to(Ang *r, u16 a, Ang b) {
    r->v = a + b.v;
}

static inline void set_ang(ds_ptr o, Ang a) {
    if (DS_FIELD_R(u16, o, 0xca) != a.v) {
        DS_FIELD_W(u16, o, 0xca, a.v);
        DS_FIELD_W(u8, o, 0xd0, 1);
    }
}

static inline s32 get_scale(double d) {
    ds_ptr mark;
    ds_ptr t_va;
    s32 *t;
    s32 v;

    mark = ds_stack_mark();
    t_va = ds_stack_alloc(sizeof(s32));
    t = DS_PTR(s32, t_va);
    func_02007f24(t_va, d);
    v = *t;
    ds_stack_restore(mark);
    return v;
}

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) ((((s64) a * (s64) b) + 0x800) >> 12);
}

static inline void n_add_f(u16 *d, Ang step) {
    Ang r, a;
    r.v = *d + step.v;
    a = r;
    *d = a.v;
}

static inline void n_sub_f(u16 *d, Ang step) {
    Ang r, a;
    r.v = *d - step.v;
    a = r;
    *d = a.v;
}

void func_02030670(ds_ptr arg0, u32 arg1, s32 arg2) {
    s32 lim;
    Ang cur;
    u8 flip;
    ds_ptr o;
    u16 d;

    DS_FIELD_R(s32, DS_FIELD_R(s32, arg0, 4), 8) &= ~0x200u;
    lim = (s32) ((((s64) DS_FIELD_R(s32, arg0, 0x14) * (s64) DS_PTR(s32, DS_ADDR(data_02101b70))[0]) + 0x800) >> 12);

    if (arg1 != 0) {
        s32 v;
        v                            = DS_FIELD_R(s32, arg0, 0x10) + get_scale(0.1);
        DS_FIELD_W(s32, arg0, 0x10, v);
        if (v > lim) {
            DS_FIELD_W(s32, arg0, 0x10, lim);
        }
    } else {
        DS_FIELD_W(s32, arg0, 0x10, DS_FIELD_R(s32, arg0, 0x10) - get_scale(0.1));
        if (DS_FIELD_R(s32, arg0, 0x10) < fx_mul(lim, get_scale(0.5))) {
            DS_FIELD_W(s32, arg0, 0x10, fx_mul(lim, get_scale(0.5)));
        }
    }

    o = (ds_ptr) DS_FIELD_R(s32, arg0, 4);
    ang_copy(&cur, DS_PTR(Ang, arg0 + 0x18));
    d = ang_diff(&DS_FIELD_R(Ang, o, 0xca), cur);
    flip = DS_FIELD_R(u8, arg0, 0x1c);
    if (flip == 0) {
        Ang step;
        ang_set(&step, 0x8000);
        n_sub_f(&d, step);
    }
    if (arg2 == -1) {
        Ang step, lim;
        ang_set(&step, 0x71c);
        n_sub_lt(&d, step, -0x2aaa, &lim);
    } else if (arg2 == 1) {
        Ang step, lim;
        ang_set(&step, 0x71c);
        n_add_gt(&d, step, 0x2aaa, &lim);
    } else if ((s16) d < 0) {
        Ang step, lim;
        ang_set(&step, 0x38e);
        n_add_gt(&d, step, 0, &lim);
    } else if ((s16) d > 0) {
        Ang step, lim;
        ang_set(&step, 0x38e);
        n_sub_lt(&d, step, 0, &lim);
    }
    if (flip == 0) {
        Ang step;
        ang_set(&step, 0x8000);
        n_add_f(&d, step);
    }
    {
        Ang k;
        ang_add_to(&k, d, cur);
        set_ang(o, k);
    }
    func_0203095c(arg0, arg1, arg2);
}
