/* Converted from lsw2-cpp (func_020bbfe8) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

/* Initialises an object that embeds a transform (func_020acc48 layout: position at
 * +0x24, scale at +0x30, rotation halfwords at +0x3C, dirty flag at +0x45):
 *  - transform = position DS_ADDR(data_020ff9b4) (zero vector), zero rotation, scale 0x1000
 *    (fixed-point 1.0) on each axis;
 *  - clears +0x48 and +0x64, chains the 64 embedded 12-byte nodes at +0x68 through
 *    their +4 links (node 63's link is not written) and stores the array end and
 *    start at +0x37C and +0x380;
 *  - clears +0x360, +0x36C..+0x378, +0x384, +0x388 and +0x398, sets +0x38C to the
 *    largest s32 and the byte at +0x39C to 1;
 *  - pops a node from the free list of DS_GLOBAL(Pool, data_0210e1ec) (+0x504), links it after the
 *    node at +0x500, makes it the head (+0x4FC) when that node was the head or the
 *    count (+0x4F8) was 0, bumps the count and stores this object as the node owner;
 *  - zeroes the six words at +0x4C, then rewrites the position from DS_ADDR(data_020ff9b4) and
 *    sets the dirty flag only if the position differs.
 * Returns the object.
 */
enum {
    FX_ONE = 0x1000
};
enum {
    NODE_COUNT = 0x40
};
enum {
    S32_MAX = 0x7FFFFFFF
};

static inline s32 vec_ne(ds_ptr a_va, ds_ptr b_va) {
    if (DS_FIELD_R(s32, a_va, 0) != DS_FIELD_R(s32, b_va, 0)
        || DS_FIELD_R(s32, a_va, 4) != DS_FIELD_R(s32, b_va, 4)
        || DS_FIELD_R(s32, a_va, 8) != DS_FIELD_R(s32, b_va, 8)) {
        return 1;
    }
    return 0;
}

/* All links in the pool and nodes are 32-bit DS addresses. */
static inline ds_ptr pool_push(ds_ptr pool_va) {
    ds_ptr node_va = DS_FIELD_R(ds_ptr, pool_va, 0x504);
    ds_ptr tail_va = DS_FIELD_R(ds_ptr, pool_va, 0x500);
    ds_ptr next_va;

    DS_FIELD_W(ds_ptr, pool_va, 0x504, DS_FIELD_R(ds_ptr, node_va, 4));
    next_va = DS_FIELD_R(ds_ptr, tail_va, 8);
    if (next_va != 0u) {
        DS_FIELD_W(ds_ptr, next_va, 4, node_va);
    }
    next_va = DS_FIELD_R(ds_ptr, tail_va, 8);
    DS_FIELD_W(ds_ptr, node_va, 8, next_va);
    DS_FIELD_W(ds_ptr, node_va, 4, tail_va);
    DS_FIELD_W(ds_ptr, tail_va, 8, node_va);
    /* ARM skips this block when tail != head AND count != 0. */
    if (tail_va == DS_FIELD_R(ds_ptr, pool_va, 0x4fc)
        || DS_FIELD_R(s32, pool_va, 0x4f8) == 0) {
        ds_ptr t = DS_FIELD_R(ds_ptr, pool_va, 0x500);
        DS_FIELD_W(ds_ptr, node_va, 8, t);
        DS_FIELD_W(ds_ptr, pool_va, 0x4fc, node_va);
    }
    DS_FIELD_W(s32, pool_va, 0x4f8, DS_FIELD_R(s32, pool_va, 0x4f8) + 1);
    return node_va;
}

static inline void vec_set(ds_ptr d_va, ds_ptr s_va) {
    if (d_va != s_va) {
        DS_FIELD_W(s32, d_va, 0, DS_FIELD_R(s32, s_va, 0));
        DS_FIELD_W(s32, d_va, 4, DS_FIELD_R(s32, s_va, 4));
        DS_FIELD_W(s32, d_va, 8, DS_FIELD_R(s32, s_va, 8));
    }
}

ds_ptr func_020bbfe8(ds_ptr arg0) {
    ds_ptr self_va = arg0;
    ds_ptr mark = ds_stack_mark();
    ds_ptr base = ds_stack_alloc(20u);
    ds_ptr rot_va = base;                       /* ARM sp+0  */
    ds_ptr scale_va = (ds_ptr) ((u32) base + 8u); /* ARM sp+8 */
    s32 i;
    s32 j;
    ds_ptr node_va;

    /* rot and scale are passed to func_020acc48 as DS addresses. */
    DS_FIELD_W(s32, scale_va, 0, FX_ONE);
    DS_FIELD_W(s32, scale_va, 4, FX_ONE);
    DS_FIELD_W(s32, scale_va, 8, FX_ONE);
    DS_FIELD_W(u16, rot_va, 0, 0u);
    DS_FIELD_W(u16, rot_va, 2, 0u);
    DS_FIELD_W(u16, rot_va, 4, 0u);
    func_020acc48(self_va, DS_ADDR(data_020ff9b4), rot_va, scale_va);

    DS_FIELD_W(s32, self_va, 0x48, 0);
    DS_FIELD_W(s32, self_va, 0x64, 0);
    for (i = 0; i < NODE_COUNT - 1; i++) {
        ds_ptr next_va = (ds_ptr) ((u32) self_va + 0x68u + (u32) (i + 1) * 12u);
        DS_FIELD_W(ds_ptr, self_va, 0x6cu + (u32) i * 12u, next_va);
    }
    DS_FIELD_W(s32, self_va, 0x360, 0);
    DS_FIELD_W(s32, self_va, 0x36c, 0);
    DS_FIELD_W(s32, self_va, 0x370, 0);
    DS_FIELD_W(s32, self_va, 0x374, 0);
    DS_FIELD_W(s32, self_va, 0x378, 0);
    DS_FIELD_W(ds_ptr, self_va, 0x37c,
               (ds_ptr) ((u32) self_va + 0x68u + (u32) NODE_COUNT * 12u));
    DS_FIELD_W(ds_ptr, self_va, 0x380,
               (ds_ptr) ((u32) self_va + 0x68u));
    DS_FIELD_W(s32, self_va, 0x384, 0);
    DS_FIELD_W(s32, self_va, 0x388, 0);
    DS_FIELD_W(s32, self_va, 0x38c, S32_MAX);
    DS_FIELD_W(s32, self_va, 0x398, 0);
    DS_FIELD_W(u8, self_va, 0x39c, 1);

    node_va = pool_push(DS_ADDR(data_0210e1ec));
    DS_FIELD_W(ds_ptr, node_va, 0, self_va);
    for (j = 0; j < 6; j++) {
        DS_FIELD_W(s32, self_va, 0x4cu + (u32) j * 4u, 0);
    }
    if (vec_ne(self_va + 0x24u, DS_ADDR(data_020ff9b4))) {
        vec_set(self_va + 0x24u, DS_ADDR(data_020ff9b4));
        DS_FIELD_W(u8, self_va, 0x45, 1);
    }
    ds_stack_restore(mark);
    return self_va;
}
