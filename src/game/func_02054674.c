/* Converted from lsw2-cpp (func_02054674) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

typedef struct {
    u8 x;
    u8 y;
    u8 cols;
    u8 rows;
} P4;

typedef struct {
    s32 x;
    s32 y;
} Fixed;

typedef struct {
    s32 x;
    s32 y;
} Out;

void func_02054674(ds_ptr out_va, ds_ptr a1, s32 a2, s32 a3, s32 a4, s32 p,
                   ds_ptr hdr_va, u32 add, u32 add2, u32 add3) {
    Out *out = (out_va != 0u) ? DS_PTR(Out, out_va) : NULL;
    s16 *hdr = (hdr_va != 0u) ? DS_PTR(s16, hdr_va) : NULL;
    ds_ptr mark, c_va, h0_va, h1_va, h2_va;
    Fixed *c;
    s16 *h0, *h1, *h2;
    P4 pp;
    s32 base;
    s32 p_arg;

    mark = ds_stack_mark();
    c_va = ds_stack_alloc((u32) sizeof(Fixed));
    h0_va = ds_stack_alloc((u32) (sizeof(s16) * 2));
    h1_va = ds_stack_alloc((u32) (sizeof(s16) * 2));
    h2_va = ds_stack_alloc((u32) (sizeof(s16) * 2));
    c = DS_PTR(Fixed, c_va);
    h0 = DS_PTR(s16, h0_va);
    h1 = DS_PTR(s16, h1_va);
    h2 = DS_PTR(s16, h2_va);

    pp.x = (u8) p;
    pp.y = (u8) ((u32) p >> 8);
    pp.cols = (u8) ((u32) p >> 16);
    pp.rows = (u8) ((u32) p >> 24);

    base = func_02054158(a2, add3);
    func_02054178(c_va, a1);
    if ((pp.x == 0) && (pp.y == 0) && (pp.cols == 0) && (pp.rows == 0)) {
        pp.cols = (u8) (c->x >> 12);
        pp.rows = (u8) (c->y >> 12);
    }
    if (pp.cols > (c->x >> 12) - pp.x) {
        pp.cols = (u8) ((c->x >> 12) - pp.x);
    }
    if (pp.rows > (c->y >> 12) - pp.y) {
        pp.rows = (u8) ((c->y >> 12) - pp.y);
    }
    p_arg = (s32) ((u32) pp.x | ((u32) pp.y << 8) |
                   ((u32) pp.cols << 16) | ((u32) pp.rows << 24));

    if (a4 == 2) {
        h2[0] = hdr[0];
        h2[1] = hdr[1];
        func_020541dc(a1 + 4, c->x >> 12, base, a3, p_arg, h2_va,
                      add, add2, add3);
    } else if (a4 == 1) {
        h1[0] = hdr[0];
        h1[1] = hdr[1];
        func_0205427c(a1 + 4, c->x >> 12, base, a3, p_arg, h1_va, add);
    } else {
        h0[0] = hdr[0];
        h0[1] = hdr[1];
        func_0205435c(a1 + 4, c->x >> 12, base, a3, p_arg, h0_va, add, add2);
    }
    out->x = pp.cols << 12;
    out->y = pp.rows << 12;
    ds_stack_restore(mark);
}
