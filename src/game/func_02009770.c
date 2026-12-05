/* Converted from lsw2-cpp (func_02009770) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* All Vec3/Box operands live in the 32-bit DS arena: out/origin/dir/box are
 * ds_ptr and the sp-local scratch vectors are ds_stack buffers. Every scalar
 * is read/written with DS_FIELD_R/W at its exact ARM word offset. */
enum {
    FX_ONE = 0x1000
};

static inline s32 fx_mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline void miss_normal(ds_ptr out, ds_ptr dir, ds_ptr n) {
    func_0200ad80(n, dir);
    DS_FIELD_W(s32, out, 0, -DS_FIELD_R(s32, n, 0));
    DS_FIELD_W(s32, out, 4, -DS_FIELD_R(s32, n, 4));
    DS_FIELD_W(s32, out, 8, -DS_FIELD_R(s32, n, 8));
}

void func_02009770(ds_ptr out, ds_ptr origin, ds_ptr dir, ds_ptr box) {
    ds_ptr mark;
    ds_ptr minB;
    ds_ptr maxB;
    ds_ptr maxT;
    ds_ptr coord;
    ds_ptr n;
    s32 bad;
    u8 inside;
    int which;
    s32 i;

    mark  = ds_stack_mark();
    minB  = ds_stack_alloc(12);
    maxB  = ds_stack_alloc(12);
    maxT  = ds_stack_alloc(12);
    coord = ds_stack_alloc(12);
    n     = ds_stack_alloc(12);

    for (i = 0; i < 3; i++) {
        s32 c = DS_FIELD_R(s32, box, 4 + i * 4);
        s32 e = DS_FIELD_R(s32, box, 0x28 + i * 4);

        DS_FIELD_W(s32, minB, i * 4, c - e);
        DS_FIELD_W(s32, maxB, i * 4, c + e);
        DS_FIELD_W(s32, maxT, i * 4, -FX_ONE);
        DS_FIELD_W(s32, coord, i * 4, 0);
    }
    inside = 1;
    bad    = 1;
    for (i = 0; i < 3; i++) {
        s32 a  = DS_FIELD_R(s32, minB, i * 4);
        s32 o  = DS_FIELD_R(s32, origin, i * 4);
        s32 b  = DS_FIELD_R(s32, dir, i * 4);
        s32 mx = DS_FIELD_R(s32, maxB, i * 4);

        if (o < a) {
            DS_FIELD_W(s32, coord, i * 4, a);
            inside = 0;
            if (b != 0) {
                DS_FIELD_W(s32, maxT, i * 4, FX_Div(a - o, b));
            }
        } else if (o > mx) {
            DS_FIELD_W(s32, coord, i * 4, mx);
            inside = 0;
            if (b != 0) {
                DS_FIELD_W(s32, maxT, i * 4, FX_Div(mx - o, b));
            }
        }
    }

    if (inside) {
        for (i = 0; i < 3; i++) {
            DS_FIELD_W(s32, coord, i * 4, DS_FIELD_R(s32, origin, i * 4));
        }
        miss_normal(out, dir, n);
        ds_stack_restore(mark);
        return;
    }

    which = 0;
    if (DS_FIELD_R(s32, maxT, 4) > DS_FIELD_R(s32, maxT, 0)) {
        which = 1;
    }
    if (DS_FIELD_R(s32, maxT, 8) > DS_FIELD_R(s32, maxT, (u32)which * 4)) {
        which = 2;
    }
    {
        s32 t = DS_FIELD_R(s32, maxT, (u32)which * 4);

        bad = (t < 0 || t > FX_ONE);
    }
    if (bad) {
        miss_normal(out, dir, n);
        ds_stack_restore(mark);
        return;
    }

    for (i = 0; i < 3; i++) {
        if (i != which) {
            s32 t = DS_FIELD_R(s32, maxT, (u32)which * 4);
            s32 p = DS_FIELD_R(s32, origin, i * 4) + fx_mul(t, DS_FIELD_R(s32, dir, i * 4));
            s32 b;
            s32 mx;

            DS_FIELD_W(s32, coord, i * 4, p);
            b  = DS_FIELD_R(s32, minB, i * 4);
            mx = DS_FIELD_R(s32, maxB, i * 4);
            if (p < b || p > mx) {
                miss_normal(out, dir, n);
                ds_stack_restore(mark);
                return;
            }
        }
    }

    switch (which) {
        case 0:
            if (DS_FIELD_R(s32, dir, 0) > 0) {
                DS_FIELD_W(s32, out, 0, -FX_ONE);
            } else {
                DS_FIELD_W(s32, out, 0, FX_ONE);
            }
            DS_FIELD_W(s32, out, 4, 0);
            DS_FIELD_W(s32, out, 8, 0);
            break;
        case 1:
            DS_FIELD_W(s32, out, 0, 0);
            if (DS_FIELD_R(s32, dir, 4) > 0) {
                DS_FIELD_W(s32, out, 4, -FX_ONE);
            } else {
                DS_FIELD_W(s32, out, 4, FX_ONE);
            }
            DS_FIELD_W(s32, out, 8, 0);
            break;
        case 2:
            DS_FIELD_W(s32, out, 0, 0);
            DS_FIELD_W(s32, out, 4, 0);
            if (DS_FIELD_R(s32, dir, 8) > 0) {
                DS_FIELD_W(s32, out, 8, -FX_ONE);
            } else {
                DS_FIELD_W(s32, out, 8, FX_ONE);
            }
            break;
        default:
            miss_normal(out, dir, n);
            break;
    }
    ds_stack_restore(mark);
}
