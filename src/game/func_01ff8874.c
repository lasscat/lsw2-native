/* Converted from lsw2-cpp (func_01ff8874) for lsw2-native (32-bit NDS Virtual Arena). */
#include "ds_compat.h"
#include "game_protos.h"

enum {
    QUERY_FLAGS_REQUIRED = 0x100000u, /* obj+8: object must have this bit */
    FLAGS_EXCLUDED       = 0x200002u, /* obj+8: any of these bits skips the object */
    OTHER_FLAGS_ANY      = 0x100004u  /* obj+8: partner needs one of these bits */
};

typedef void (*HitFn)(ds_ptr self_va, ds_ptr hit_va);

/* Lowered decl-only C++ vtable class Shape to DS_VCALL */

/*
 * For every object in the current table entry's list (index DS_GLOBAL(s32, data_027e02a4))
 * whose flags qualify and whose shape (+0x24) is present and enabled (+0x26):
 * fill a Box through the shape, bump the global visit stamp (DS_GLOBAL(s32, data_021019d8))
 * and walk every partner object returned by the cell iterator for that box.
 * Each partner is visited once per query (its +0x28 takes the stamp). The
 * partner's +0x24 part is tested against the query shape (func_01ff84bc)
 * when the mask table DS_ADDR(data_027e0174)[obj type] has the partner's type bit
 * (+0x84), and then the query's +0x1c callback gets the partner. The
 * partner's +0x20 part, when it passes func_01ff84bc, fires the query's
 * +0x18 callback (mask DS_ADDR(SDK_AUTOLOAD_DTCM_START)[obj type]) and the partner's
 * +0x14 callback with the query object (mask DS_ADDR(data_027e00f8)[partner type]).
 * The final stamp is written back to DS_GLOBAL(s32, data_021019d8).
 */
void func_01ff8874(void) {
    ds_ptr sp_mark     = ds_stack_mark();
    ds_ptr box_va      = ds_stack_alloc(24u);
    ds_ptr it_va       = ds_stack_alloc(24u);
    ds_ptr hit_va      = ds_stack_alloc(8u);
    ds_ptr pair_hit_va = ds_stack_alloc(8u);
    s32 stamp;
    ds_ptr link_va;
    ds_ptr node_va;
    ds_ptr obj_va;
    ds_ptr shape_va;
    ds_ptr other_va;
    ds_ptr part_va;
    s32 *zp;

    {
        ds_ptr slot_va = DS_ADDR(data_02101a64) + (u32)DS_GLOBAL(s32, data_027e02a4) * 0x38u;
        link_va = DS_FIELD_R(ds_ptr, slot_va, 4u);
    }
    stamp = DS_GLOBAL(s32, data_021019d8);
    while (link_va != 0u) {
        obj_va  = DS_FIELD_R(ds_ptr, link_va, 0u);
        link_va = DS_FIELD_R(ds_ptr, link_va, 4u);
        if (!(DS_FIELD_R(u32, obj_va, 8u) & QUERY_FLAGS_REQUIRED) || (DS_FIELD_R(u32, obj_va, 8u) & FLAGS_EXCLUDED)) {
            continue;
        }
        shape_va = DS_FIELD_R(ds_ptr, obj_va, 0x24u);
        if (shape_va == 0u || DS_FIELD_R(u8, shape_va, 0x26u) == 0u) {
            continue;
        }
        zp = DS_PTR(s32, box_va);
        {
            s32 *z_end = zp + 6;
            do {
                *zp++ = 0;
            } while (zp < z_end);
        }
        DS_VCALL(shape_va, 0x04u, void (*)(ds_ptr, ds_ptr), shape_va, box_va);
        stamp++;
        func_020555c4(it_va, (s32)DS_ADDR(data_021094ac), box_va);
        while (!func_02055684(it_va)) {
            for (node_va = (ds_ptr)func_02055660(it_va); node_va != 0u; node_va = DS_FIELD_R(ds_ptr, node_va, 4u)) {
                other_va = DS_FIELD_R(ds_ptr, node_va, 0u);
                if (!(DS_FIELD_R(u32, other_va, 8u) & OTHER_FLAGS_ANY)) {
                    continue;
                }
                if (DS_FIELD_R(u32, other_va, 8u) & FLAGS_EXCLUDED) {
                    continue;
                }
                if (obj_va == other_va || DS_FIELD_R(s32, other_va, 0x28u) == stamp) {
                    continue;
                }
                DS_FIELD_W(s32, other_va, 0x28u, stamp);
                part_va = DS_FIELD_R(ds_ptr, other_va, 0x24u);
                if (part_va != 0u && DS_FIELD_R(u8, part_va, 0x26u) != 0u &&
                    (DS_PTR(u32, DS_ADDR(data_027e0174))[DS_FIELD_R(s32, obj_va, 0x84u)] & (1u << DS_FIELD_R(s32, other_va, 0x84u))) &&
                    func_01ff84bc(shape_va, part_va) != 0) {
                    DS_FIELD_W(ds_ptr, hit_va, 0u, other_va);
                    DS_ICALL(DS_FIELD_R(ds_ptr, obj_va, 0x1cu), HitFn, obj_va, hit_va);
                }
                part_va = DS_FIELD_R(ds_ptr, other_va, 0x20u);
                if (part_va != 0u && DS_FIELD_R(u8, part_va, 0x26u) != 0u && func_01ff84bc(shape_va, part_va) != 0) {
                    if (DS_PTR(u32, DS_ADDR(SDK_AUTOLOAD_DTCM_START))[DS_FIELD_R(s32, obj_va, 0x84u)] & (1u << DS_FIELD_R(s32, other_va, 0x84u))) {
                        DS_FIELD_W(ds_ptr, pair_hit_va, 0u, other_va);
                        DS_ICALL(DS_FIELD_R(ds_ptr, obj_va, 0x18u), HitFn, obj_va, pair_hit_va);
                    }
                    if (DS_PTR(u32, DS_ADDR(data_027e00f8))[DS_FIELD_R(s32, other_va, 0x84u)] & (1u << DS_FIELD_R(s32, obj_va, 0x84u))) {
                        DS_FIELD_W(ds_ptr, pair_hit_va, 0u, obj_va);
                        DS_ICALL(DS_FIELD_R(ds_ptr, other_va, 0x14u), HitFn, other_va, pair_hit_va);
                    }
                }
            }
            func_02055630(it_va);
        }
    }
    DS_GLOBAL(s32, data_021019d8) = stamp;
    ds_stack_restore(sp_mark);
}
