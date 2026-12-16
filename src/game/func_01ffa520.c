/* Converted from lsw2-cpp (func_01ffa520) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* All DS-resident structures are addressed with ds_ptr and DS_FIELD_R/W at the
 * frozen ARM byte offsets. sp-local scalars/vectors are ds_stack buffers whose
 * ds_ptr is passed to the callees. */
enum {
    GRID_MASK    = 0xF,
    GRID_SHIFT   = 5,
    POS_Y_OFFSET = 0x4000,
    LIGHT_INDEX  = 3
};

void func_01ffa520(ds_ptr grid_va, ds_ptr pos_va, s32 flags) {
    ds_ptr mark;
    ds_ptr p;
    ds_ptr bestDist;
    ds_ptr dist;
    ds_ptr d;
    ds_ptr dir;
    ds_ptr scale;
    ds_ptr color;
    ds_ptr best;
    ds_ptr n;
    s32 zi;
    s32 xi;
    s32 k;

    mark     = ds_stack_mark();
    p        = ds_stack_alloc(12);
    bestDist = ds_stack_alloc(4);
    dist     = ds_stack_alloc(4);
    d        = ds_stack_alloc(12);
    dir      = ds_stack_alloc(12);
    scale    = ds_stack_alloc(4);
    color    = ds_stack_alloc(2);

    if ((DS_GLOBAL(u32, data_02104d90) & 2) || game_save_is_extra_enabled((s32)DS_ADDR(data_02104d90), 2) != 0) {
        func_02061a9c(grid_va, 3);
        ds_stack_restore(mark);
        return;
    }
    best = 0;
    DS_FIELD_W(s32, p, 0, DS_FIELD_R(s32, pos_va, 0));
    DS_FIELD_W(s32, p, 4, DS_FIELD_R(s32, pos_va, 4));
    DS_FIELD_W(s32, p, 8, DS_FIELD_R(s32, pos_va, 8));
    DS_FIELD_W(s32, p, 4, DS_FIELD_R(s32, p, 4) + POS_Y_OFFSET);
    func_02007f24(bestDist, 2147483647.0);
    if (flags & 1) {
        zi = DS_FIELD_R(s32, p, 8) >> (func_0201aaec() + GRID_SHIFT);
        xi = DS_FIELD_R(s32, p, 0) >> (func_0201aaec() + GRID_SHIFT);
        n = DS_FIELD_R(ds_ptr, grid_va, 0x94 + (u32)(xi & GRID_MASK) * 64 + (u32)(zi & GRID_MASK) * 4);
        while (n != 0) {
            ds_ptr item = DS_FIELD_R(ds_ptr, n, 0);

            DS_FIELD_W(s32, d, 0, DS_FIELD_R(s32, item, 0x1C) - DS_FIELD_R(s32, pos_va, 0));
            DS_FIELD_W(s32, d, 4, DS_FIELD_R(s32, item, 0x20) - DS_FIELD_R(s32, pos_va, 4));
            DS_FIELD_W(s32, d, 8, DS_FIELD_R(s32, item, 0x24) - DS_FIELD_R(s32, pos_va, 8));
            func_020111c4(dist, d);
            if (DS_FIELD_R(s32, dist, 0) < DS_FIELD_R(s32, bestDist, 0)) {
                DS_FIELD_W(s32, bestDist, 0, DS_FIELD_R(s32, dist, 0));
                best = item;
            }
            n = DS_FIELD_R(ds_ptr, n, 4);
        }
    }
    if (best != 0) {
        func_0206205c(best, 3, p);
        ds_stack_restore(mark);
        return;
    }
    func_02007f24(scale, 0.9);
    k = DS_GLOBAL(s32, data_020ff9a8);
    DS_FIELD_W(s32, dir, 0, k);
    DS_FIELD_W(s32, dir, 4, k);
    DS_FIELD_W(s32, dir, 8, -DS_FIELD_R(s32, scale, 0));
    DS_FIELD_W(u16, color, 0, 0);
    DS_FIELD_W(u16, DS_ADDR(data_027e0874), 0x3C, DS_FIELD_R(u16, color, 0));
    DS_FIELD_W(s32, DS_ADDR(data_027e0874), 0x30, DS_FIELD_R(s32, dir, 0));
    DS_FIELD_W(s32, DS_ADDR(data_027e0874), 0x34, DS_FIELD_R(s32, dir, 4));
    DS_FIELD_W(s32, DS_ADDR(data_027e0874), 0x38, DS_FIELD_R(s32, dir, 8));
    ds_stack_restore(mark);
}
