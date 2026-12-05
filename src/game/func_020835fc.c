/* Converted from lsw2-cpp (func_020835fc) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct Bounds {
    s32 pad0;
    s32 cx, cy, cz;
    s32 ex, ey, ez;
    u8 kind;
} Bounds;

/* func_02007f24 writes a DS word at a ds_ptr passed in r0 (0.5 in r1:r2). */
static inline s32 half(void) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr h_va = ds_stack_alloc((u32) sizeof(s32));
    func_02007f24(h_va, 0.5);
    s32 h = DS_FIELD_R(s32, h_va, 0);
    ds_stack_restore(mark);
    return h;
}

enum {
    FX_SHIFT = 12,
    FX_ROUND = 0x800
};

/* 20.12 fixed-point multiply, rounded to nearest. */
static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + FX_ROUND) >> FX_SHIFT);
}

static inline s32 half_arg(const s32 *ext) {
    ds_ptr mark = ds_stack_mark();
    ds_ptr h_va = ds_stack_alloc((u32) sizeof(s32));
    func_02007f24(h_va, 0.5);
    s32 h = DS_FIELD_R(s32, h_va, 0);
    ds_stack_restore(mark);
    return fx_mul(*ext, h);
}

/*
 * Returns 1 when point p passes the test selected by b->kind, else 0.
 * kind 0: p[0..2] lies within c -/+ e * 0.5 on all three axes.
 * kind 1: func_0200aef8(p, &b->cx, ex * 0.5) decides.
 * kind 2: p[1] lies within cy -/+ ey * 0.5, then func_0201eec4(p, &b->cx, ex) decides.
 */
s32 func_020835fc(ds_ptr b_va, ds_ptr p_va) {
    Bounds *b = (b_va != 0u) ? DS_PTR(Bounds, b_va) : NULL;
    s32 *p = (p_va != 0u) ? DS_PTR(s32, p_va) : NULL;
    /* ARM `add r1, r5, #4`: cx is the word at b_va+4. */
    ds_ptr cx_va = b_va + 4u;
    int bound;

    switch (b->kind) {
        case 0:
            bound = fx_mul(b->ex, half());
            bound = b->cx - bound;
            if (p[0] < bound) {
                break;
            }
            bound = fx_mul(b->ex, half());
            bound = b->cx + bound;
            if (p[0] > bound) {
                break;
            }
            bound = fx_mul(b->ey, half());
            bound = b->cy - bound;
            if (p[1] < bound) {
                break;
            }
            bound = fx_mul(b->ey, half());
            bound = b->cy + bound;
            if (p[1] > bound) {
                break;
            }
            bound = fx_mul(b->ez, half());
            bound = b->cz - bound;
            if (p[2] < bound) {
                break;
            }
            bound = fx_mul(b->ez, half());
            bound = b->cz + bound;
            if (p[2] > bound) {
                break;
            }
            return 1;
        case 1:
            if (func_0200aef8(p_va, cx_va, half_arg(&b->ex)) != 0) {
                return 1;
            }
            break;
        case 2:
            bound = fx_mul(b->ey, half());
            bound = b->cy - bound;
            if (p[1] < bound) {
                break;
            }
            bound = fx_mul(b->ey, half());
            bound = b->cy + bound;
            if (p[1] > bound) {
                break;
            }
            if (func_0201eec4(p_va, cx_va, b->ex) != 0) {
                return 1;
            }
            break;
    }
    return 0;
}
